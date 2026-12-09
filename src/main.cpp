// ============================================================================
//  main.cpp  -  Lab 0 demo: "walk a '@' around a room".
//
//  This is deliberately small. Its job is to prove that your toolchain works:
//  it builds, it runs, and you can stop it in the debugger.
//
//  Controls: arrow keys or W/A/S/D to move, Q or ESC to quit.
//
//  LAB 0 TASKS
//    1. Build and run it.
//    2. Put a breakpoint on the line marked BREAKPOINT HERE, run under the
//       debugger, press a key, and read the value of `key` in the Variables
//       panel. Screenshot that and hand it in.
//    3. Uncomment the line marked DELIBERATE BUG, rebuild, run, and read what
//       AddressSanitizer tells you. Then put the comment back.
// ============================================================================
#include "grid.h"
#include "platform.h"

#include <iostream>
#include <string>

const int ROOM_WIDTH  = 32;
const int ROOM_HEIGHT = 12;

// Draws the walls of the room into the grid.
// `static` here gives the function internal linkage: each translation unit
// that includes this file gets its own private copy, so it cannot collide
// with a same-named function elsewhere in the program.
static void draw_walls(Grid &room) {
    room.fill(' ');
    for (int x = 0; x < room.width(); ++x) {
        room.set(x, 0, '#');
        room.set(x, room.height() - 1, '#');
    }
    for (int y = 0; y < room.height(); ++y) {
        room.set(0, y, '#');
        room.set(room.width() - 1, y, '#');
    }
}

static bool is_wall(const Grid &room, int x, int y) {
    return room.get(x, y, '#') == '#';
}

int main() {
    Grid room(ROOM_WIDTH, ROOM_HEIGHT);

    int player_x = ROOM_WIDTH / 2;
    int player_y = ROOM_HEIGHT / 2;
    int steps    = 0;

    platform::RawMode raw;          // keyboard set up here, restored on return
    platform::show_cursor(false);
    platform::clear_screen();

    bool running = true;
    while (running) {
        draw_walls(room);
        room.set(player_x, player_y, '@');

        platform::cursor_home();
        std::cout << room.to_string();
        std::cout << "steps: " << steps << "    arrows/WASD to move, Q to quit    \n";
        std::cout.flush();

        if (!platform::key_pressed()) {
            platform::sleep_ms(16);
            continue;
        }

        const int key = platform::read_key();   // <<< BREAKPOINT HERE

        int dx = 0;
        int dy = 0;
        switch (key) {
            case platform::KEY_UP:    case 'w': case 'W': dy = -1; break;
            case platform::KEY_DOWN:  case 's': case 'S': dy = +1; break;
            case platform::KEY_LEFT:  case 'a': case 'A': dx = -1; break;
            case platform::KEY_RIGHT: case 'd': case 'D': dx = +1; break;
            case platform::KEY_ESC:   case 'q': case 'Q': running = false; break;
            default: break;
        }

        if (!is_wall(room, player_x + dx, player_y + dy)) {
            player_x += dx;
            player_y += dy;
            if (dx != 0 || dy != 0) ++steps;
        }

        // ---- DELIBERATE BUG -------------------------------------------------
        // Uncomment ONE line below, rebuild, and read the sanitizer report.
        // Each one is a different classic pointer mistake.
        //
        // room.data()[room.cell_count()] = 'X';   // writing one past the end
        // char *stolen = room.data(); delete[] stolen;  // freeing memory you do not own
        // ---------------------------------------------------------------------
    }

    platform::show_cursor(true);
    platform::clear_screen();
    std::cout << "You took " << steps << " steps. Goodbye.\n";
    return 0;
}
