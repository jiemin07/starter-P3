# P3 Tetris — 架构设计与接口契约

## 模块与文件清单

| 文件对 | 唯一职责 | 主要类型 | 持有堆内存 |
| --- | --- | --- | --- |
| `src/piece.h` / `src/piece.cpp` | 七种方块形状与 4 个旋转态 | `Piece` | 否 |
| `src/board.h` / `src/board.cpp` | 10×20 井：适配、锁定、消行、行下落 | `Board` | **是**（Rule of Three） |
| `src/score_table.h` / `src/score_table.cpp` | 前 5 高分、文件读写、不可信输入校验 | `ScoreTable` | **是**（Rule of Three） |
| `src/game.h` / `src/game.cpp` | 规则与状态机：重力、计分、level、暂停、结束、重开 | `Game` | 否（值成员组合） |
| `src/screen.h` / `src/screen.cpp` | 渲染一帧 + 键盘到命令的映射 | `Screen`、`enum class Command` | 否 |
| `src/main.cpp` | 组装对象、主循环、退出清理 | — | 否 |

课程提供、**不改动**：`src/grid.h` / `src/grid.cpp`（参考实现）、`include/platform.h`、`include/tiny_test.h`。
`Grid` 本设计中不使用；`Screen` 直接用 `Piece::cell_at()` 画 NEXT 预览。

依赖方向严格单向：`main → screen → game → board / piece / score_table`。
`Game` 不包含 `screen.h`，渲染由 `main` 调 `screen.draw(game)`，避免循环包含。

---

## 一、接口签名（全部类的完整声明）

### 1. `Piece`

```cpp
// src/piece.h
#ifndef COURSE_PIECE_H
#define COURSE_PIECE_H

// 七种方块，顺序固定，供随机选块时用整数索引。
enum class PieceType {
    I = 0, O = 1, T = 2, S = 3, Z = 4, J = 5, L = 6
};

class Piece {
public:
    // state 是 0..3 的旋转态；越界时按 0 处理（构造是外部输入，用 assert 更合适，
    // 但默认参数允许直接写 Piece()，故此处按"取模"语义归一）。
    Piece(PieceType type = PieceType::I, int state = 0);

    PieceType type() const;
    int       state() const;

    // 顺时针旋转一次：state_ = (state_ + 1) % 4。
    void rotate_cw();

    // 重新设置为某种方块的 0 态（用于换块 / 重开）。
    void reset(PieceType type);

    // 4×4 包围盒内 (row, col) 是否被方块占据。row/col 越界返回 false。
    bool cell_at(int row, int col) const;

    // 用于显示的字符，如 'I' 'O' 'T'。
    char glyph() const;

    // 方块种类的总数（7），以及把 0..6 的整数映射回 PieceType。
    static int       type_count();
    static PieceType type_from_index(int index);

private:
    PieceType type_;
    int       state_;
};

#endif // COURSE_PIECE_H
```

### 2. `Board`

```cpp
// src/board.h
#ifndef COURSE_BOARD_H
#define COURSE_BOARD_H

#include "piece.h"

class Board {
public:
    // 默认 10×20；测试里可建 4×3、7×4 等不同尺寸。
    // 前置条件：width、height 均为正，违反时用 assert()，不抛异常。
    Board(int width = 10, int height = 20, char fill = ' ');

    // ---- Rule of Three ----
    Board(const Board &other);            // 深拷贝：分配新块并复制字节
    Board &operator=(const Board &other); // 深拷贝，对 a = a 安全
    ~Board();                             // delete[] cells_

    // ---- 尺寸 ----
    int width() const;
    int height() const;

    // ---- 访问 ----
    bool in_bounds(int x, int y) const;
    char get(int x, int y, char fallback = ' ') const; // 越界返回 fallback
    bool set(int x, int y, char value);                // 越界返回 false，不写入

    // 不检查边界的访问，调用者必须先自行确认在界内。
    // 这里就是 §3.4 要求的索引算术：cells_[y * width_ + x]。
    char       &at(int x, int y);
    const char &at(int x, int y) const;

    // ---- 规则查询 ----
    // 把 piece 放在左上角 (x, y) 时，四个格子是否全部在界内且落在空格上。
    bool fits(const Piece &piece, int x, int y) const;

    // 把 piece 的四个格子写入井中，字符用 fill。
    // 前置条件：调用者已用 fits() 确认可放。
    void lock(const Piece &piece, int x, int y, char fill);

    // 消除所有满行，上方行整体下落；返回消除的行数（0..4）。
    int clear_full_lines();

    // 全部格子设为 fill。
    void clear(char fill = ' ');

    // ---- 原始访问（用于测试与调试）----
    char       *data();
    const char *data() const;
    int         cell_count() const;

private:
    int   width_;
    int   height_;
    char *cells_;   // 拥有；width_ * height_ 个字符，行主序
};

#endif // COURSE_BOARD_H
```

### 3. `ScoreTable`

```cpp
// src/score_table.h
#ifndef COURSE_SCORE_TABLE_H
#define COURSE_SCORE_TABLE_H

#include <string>

class ScoreTable {
public:
    enum { CAPACITY = 5 };

    ScoreTable();

    // ---- Rule of Three ----
    ScoreTable(const ScoreTable &other);
    ScoreTable &operator=(const ScoreTable &other);
    ~ScoreTable();

    // ---- 查询 ----
    int count() const;      // 0..CAPACITY
    int at(int index) const; // 越界返回 0

    // 插入一个分数：保持降序，超过 CAPACITY 时丢弃最小者。
    // 负数视为无效，返回 false 且不改变表。
    bool insert(int score);

    // ---- 文件 ----
    // 读取失败（文件不存在、不可读、路径是目录、内容全为垃圾）时清空并返回 false，
    // 但绝不崩溃、绝不写出界。成功返回 true。
    bool load(const std::string &path);

    // 写文件失败（无权限、路径被目录占用）返回 false，游戏继续运行。
    bool save(const std::string &path) const;

private:
    int *entries_;   // 拥有；new int[CAPACITY]
    int  count_;
};

#endif // COURSE_SCORE_TABLE_H
```

### 4. `Game`

```cpp
// src/game.h
#ifndef COURSE_GAME_H
#define COURSE_GAME_H

#include "board.h"
#include "piece.h"
#include "score_table.h"

class Game {
public:
    enum class State {
        Running,
        Paused,
        GameOver
    };

    Game();

    // 开始一局新游戏：清空井、分数归零、level 归 1、生成 current 与 next。
    void reset();

    // 重力一步：当前方块能下落则下移一行，否则锁定、消行、生成下一块。
    // 暂停或结束时调用无效果。
    void tick();

    // 移动与旋转；被拒绝时返回 false 且状态不变（不产生任何修改）。
    bool move_left();
    bool move_right();
    bool rotate();       // 顺时针；不适合时整体拒绝
    bool soft_drop();    // 下降一行
    void hard_drop();    // 直接落到底部并锁定

    // 暂停 / 恢复：Running <-> Paused；GameOver 下无效果。
    void toggle_pause();

    // ---- 状态查询 ----
    State state() const;
    int   score() const;
    int   lines() const;
    int   level() const;   // 1 + lines() / 10

    // ---- 渲染所需的只读视图 ----
    const Board      &board() const;
    const Piece      &current_piece() const;
    const Piece      &next_piece() const;
    int               piece_x() const;
    int               piece_y() const;
    const ScoreTable &scores() const;

    // ---- 高分文件的转发（main 在启动 / 退出时调用）----
    bool load_scores(const std::string &path);
    bool save_scores(const std::string &path) const;

private:
    // 生成下一块：current_ = next_，next_ 随机；若 current_ 在出生位置放不下，
    // 转入 GameOver 并把本局分数交给 scores_。
    void spawn();

    // 把当前方块锁定、消行、按规则加分并更新 level。
    void lock_current();

    // 在当前 level 下，每隔多少帧下落一次（随 level 递减，下限 2）。
    int drop_frames() const;

    Board      board_;      // 值成员，独占自己的堆内存
    Piece      current_;
    Piece      next_;
    ScoreTable scores_;

    int   piece_x_;
    int   piece_y_;
    int   score_;
    int   lines_;
    int   tick_;
    State state_;
};

#endif // COURSE_GAME_H
```

### 5. `Screen`

```cpp
// src/screen.h
#ifndef COURSE_SCREEN_H
#define COURSE_SCREEN_H

#include <string>

#include "game.h"

// 一次按键被翻译成的"意图"，Game 只认识这些，不认识原始键码。
enum class Command {
    None,
    Left,
    Right,
    Rotate,
    SoftDrop,
    HardDrop,
    Pause,
    Restart,
    Quit
};

class Screen {
public:
    Screen();

    // 键码 -> 命令。箭头用 platform::KEY_*，其余用 ASCII。
    // 不认识的键一律返回 Command::None。
    Command map_key(int key) const;

    // 把整个画面拼成一个字符串并一次性输出（cursor_home 后调用，避免闪烁）。
    void draw(const Game &game) const;

private:
    // 把一帧完整拼成字符串：井 + 边框 + NEXT + 状态栏 + 暂停/结束消息。
    std::string build_frame(const Game &game) const;
};

#endif // COURSE_SCREEN_H
```

### 6. `main.cpp`（不是类，只列流程）

```
platform::RawMode raw;
platform::show_cursor(false);
Game game;
game.load_scores("scores.txt");   // 失败按空表处理
game.reset();
platform::clear_screen();
while (running) {
    Screen::Command cmd = Command::None;
    if (platform::key_pressed()) cmd = screen.map_key(platform::read_key());
    dispatch(cmd, game, running);        // Left/Right/Rotate/SoftDrop/HardDrop/Pause/Restart/Quit
    game.tick();                          // 内部自己判断 Paused / GameOver
    screen.draw(game);
    platform::sleep_ms(16);
}
platform::show_cursor(true);
game.save_scores("scores.txt");       // 失败静默
打印最终分数
```

---

## 二、完整架构图

```mermaid
flowchart TB

    subgraph ENTRY["入口"]
        MAIN["main.cpp<br/>组装对象 · 主循环 · 退出清理"]
    end

    subgraph VIEW["表现层"]
        SCREEN["screen.h/.cpp<br/>Screen<br/>map_key() · draw()"]
    end

    subgraph RULES["规则层"]
        GAME["game.h/.cpp<br/>Game<br/>tick · move · rotate · pause<br/>score · lines · level"]
    end

    subgraph DATA["数据层"]
        BOARD["board.h/.cpp<br/>Board 10×20<br/>Rule of Three · at(x,y) 索引算术"]
        PIECE["piece.h/.cpp<br/>Piece<br/>4 态 × 4×4 · rotate_cw()"]
        SCORE["score_table.h/.cpp<br/>ScoreTable 前 5 条<br/>Rule of Three · load / save"]
        FILE[("scores.txt<br/>每行一个整数")]
    end

    subgraph PROVIDED["课程提供（不改动）"]
        PLATFORM["platform.h<br/>RawMode · key_pressed · read_key<br/>cursor_home · sleep_ms"]
        TINY["tiny_test.h"]
        GRID["grid.h/.cpp<br/>Grid（参考实现，本设计未使用）"]
    end

    subgraph TESTS["测试（course_add_test 注册）"]
        TP["test_piece"]
        TB["test_board"]
        TS["test_score"]
        TG["test_game"]
    end

    subgraph STATES["Game::State 状态机"]
        direction LR
        S_RUN(["Running"])
        S_PAUSE(["Paused"])
        S_OVER(["GameOver"])
        S_EXIT(["退出循环"])
        S_RUN -->|"p"| S_PAUSE
        S_PAUSE -->|"p"| S_RUN
        S_RUN -->|"spawn 无空间"| S_OVER
        S_OVER -->|"r / reset()"| S_RUN
        S_RUN -->|"q · Esc"| S_EXIT
        S_PAUSE -->|"q · Esc"| S_EXIT
        S_OVER -->|"q · Esc"| S_EXIT
    end

    subgraph LOOP["主循环（每帧 16 ms）"]
        direction LR
        L1{"key_pressed()?"}
        L2["read_key() → map_key()"]
        L3["dispatch(Command) → Game"]
        L4["Game::tick()<br/>暂停/结束时内部跳过"]
        L5["Screen::draw()<br/>整帧拼成 std::string"]
        L6["cursor_home() + 一次 cout"]
        L7["sleep_ms(16)"]
        L1 -->|"是"| L2
        L2 --> L3
        L3 --> L4
        L1 -->|"否"| L4
        L4 --> L5
        L5 --> L6
        L6 --> L7
        L7 -->|"下一帧"| L1
    end

    %% 所有权（值成员 / 独占堆内存）
    MAIN ==>|"拥有"| SCREEN
    MAIN ==>|"拥有"| GAME
    GAME ==>|"值成员 board_"| BOARD
    GAME ==>|"值成员 current_ / next_"| PIECE
    GAME ==>|"值成员 scores_"| SCORE

    %% 调用依赖
    SCREEN -->|"只读 const 接口"| GAME
    BOARD -->|"fits / lock 读形状"| PIECE
    SCORE -.->|"<fstream> 不可信输入"| FILE

    %% 入口 · 循环 · 平台
    MAIN --> L1
    MAIN -->|"RawMode · show_cursor"| PLATFORM
    L2 -->|"取键"| PLATFORM
    L3 --> GAME
    L3 --> S_RUN
    L5 --> SCREEN
    SCREEN -->|"key_pressed / read_key"| PLATFORM
    S_EXIT -->|"save_scores · 恢复终端"| SCORE

    %% 测试挂载
    TINY --> TP
    TINY --> TB
    TINY --> TS
    TINY --> TG
    TP --> PIECE
    TB --> BOARD
    TB --> PIECE
    TS --> SCORE
    TG --> GAME
```

图例：`==>` 所有权（值成员组合 / 独占堆内存）；`-->` 调用依赖；`-.->` 文件 I/O；
圆角框是状态机节点；菱形是每帧的分支。

---

## 三、规则数值（实现时照此填）

| 项目 | 规则 |
| --- | --- |
| 井尺寸 | 10 列 × 20 行 |
| 出生位置 | `piece_x_ = 3`、`piece_y_ = 0`（4×4 包围盒左上角） |
| 消行得分 | 1/2/3/4 行 → 100/300/500/800，乘以当前 level |
| level | `1 + lines_ / 10` |
| 重力 | `drop_frames()`：level 1 约 31 帧（16 ms/帧 ≈ 2 行/秒），每升一级减少 3 帧，下限 2 |
| 旋转 | 无 wall kick，不适合则整体拒绝 |
| 游戏结束 | `spawn()` 时 current_ 在出生位置 `fits() == false` |

## 四、分数文件格式与"不可信输入"处理

- 格式：每行一个整数，最多 5 条有效记录。
- 读取：`<fstream>` + `std::getline`，用 `<cstdlib>` 的 `std::strtol` 解析并检查 `endptr`
  （**不用 `std::stoi`**，它会抛异常，本课程禁止异常）。
- 拒绝：空行、尾部带垃圾的行、负数、大于 1,000,000,000 的数。
- 限制：最多读取 1,000 行，防止超大文件拖死程序。
- 打开失败、路径是目录、文件名被目录占用 → 视为空表，返回 `false`，游戏照常运行。
- 只在退出时 `save()`，失败静默继续。

## 五、测试矩阵（对齐检查器的破坏手法）

| 测试文件 | 用例（测试名写成句子） | 覆盖 |
| --- | --- | --- |
| `tests/test_piece.cpp` | `rotating_four_times_returns_to_the_start`、`the_i_piece_is_vertical_after_one_rotation`、`cell_at_outside_the_box_is_false` | 方块与旋转 |
| `tests/test_board.cpp` | `a_piece_fits_when_the_space_below_is_empty`、`locking_a_piece_writes_its_four_cells`、`clearing_one_full_row_shifts_rows_down`、`clearing_two_rows_at_once_returns_two`、`a_copied_board_has_its_own_memory`、`assigning_between_different_sizes_reallocates`、`assigning_a_board_to_itself_is_harmless`、`a_board_passed_by_value_is_independent`、`cell_two_two_lives_at_row_major_index` | §3.2、§3.4 |
| `tests/test_score.cpp` | `inserting_keeps_only_the_five_best_in_order`、`a_junk_line_is_ignored`、`a_negative_score_is_rejected`、`a_huge_number_does_not_overflow`、`a_file_with_thousands_of_lines_is_capped`、`a_missing_file_loads_as_empty`、`a_directory_named_like_the_file_is_not_a_crash`、`a_copied_score_table_has_its_own_memory` | §3.5 |
| `tests/test_game.cpp` | `clearing_one_line_scores_one_hundred_times_level`、`level_is_one_plus_lines_over_ten`、`pausing_stops_the_gravity`、`restart_resets_the_board_and_score`、`game_over_when_a_new_piece_has_no_room` | §1、§3.6 |

Rule of Three 的三个"破坏点"对应测试：

| 检查器破坏方式 | 谁会响 |
| --- | --- |
| 删掉析构里的 `delete[]` | 任一创建并销毁 `Board` 的测试 + LeakSanitizer（`ctest` 已开 `detect_leaks=1`） |
| 拷贝构造改成共享指针 | `a_copied_board_has_its_own_memory`（`data() != data()`，改副本原件不变） |
| 赋值先释放旧块、不自检 | `assigning_a_board_to_itself_is_harmless`（use-after-free 被 ASan 抓到） |
