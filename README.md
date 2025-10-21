# ANSI Color Animation (`ansi_colour.c`) Documentation

This document provides a detailed breakdown of the C program `ansi_colour.c`, which demonstrates how to create a dynamic, in-place text animation in a standard terminal using ANSI escape codes.

## 1. Program Overview

The application performs the following actions:
1.  Clears the terminal screen.
2.  Prints a block of static text.
3.  Enters an infinite loop where it continuously picks random characters from the displayed text and redraws them in a new random color.

This creates a shimmering, "glitching" effect without causing the screen to scroll or redraw entirely. The program ensures a clean exit by catching the `Ctrl+C` signal to restore the terminal to its normal state.

## 2. Core Concepts

The program is built on a few key terminal programming concepts:

*   **ANSI Escape Codes**: These are special sequences of characters that, when printed to the terminal, are interpreted as commands rather than displayable text. This program uses them to:
    *   Clear the screen (`\033[2J`).
    *   Move the cursor to an absolute position (`\033[<row>;<col>H`).
    *   Change text color (e.g., `\033[31m` for red).
    *   Reset all text attributes (`\033[0m`).
    *   Hide (`\033[?25l`) and show (`\033[?25h`) the cursor.
*   **Signal Handling**: The program registers a handler for the `SIGINT` signal, which is sent when the user presses `Ctrl+C`. This allows the program to intercept the termination request, run a cleanup function to restore the cursor and text color, and then exit gracefully.
*   **Output Buffering**: Standard I/O is often buffered. To ensure that commands are sent to the terminal immediately for a smooth animation, `fflush(stdout)` is used to force the output buffer to be written to the screen.

## 3. Code Breakdown

The program's logic can be split into three main parts: Setup, Initial Drawing, and the Animation Loop.

### 3.1. Setup and Initial Drawing

First, the program sets up the environment. It registers the `handle_exit` function to manage `Ctrl+C`, hides the cursor, and clears the screen. It then iterates through a hardcoded string (`text_block`), printing it to the screen.

Crucially, as it prints each character, it checks if it's a printable character (not a space or newline). If it is, it stores the character and its calculated row/column coordinates in an array of `CharPos` structs. This array acts as a map of all characters that can be animated later.

```mermaid
graph TD
    A["Start main()"] --> B[Setup: Signal Handler, Hide Cursor, Clear Screen];
    B --> C{Loop through `text_block`};
    C -- For each character --> D{Is it a newline?};
    D -- Yes --> E[Advance to next line on screen];
    D -- No --> F[Print character];
    F --> G{"Is it a printable char (not space)?"};
    G -- Yes --> H["Store character and its (row, col) position"];
    H --> C;
    E --> C;
    G -- No --> C;
    C -- End of text --> I[Proceed to Animation Loop];
```

### 3.2. The Animation Loop

Once the text is on the screen and all character positions are stored, the program enters an infinite `while(1)` loop. In each iteration, it:
1.  Picks a random index to select a character from the `positions` array.
2.  Picks a random color from the `colors` array.
3.  Uses an ANSI escape code (`\033[<row>;<col>H`) to move the cursor directly to the stored coordinates of the chosen character.
4.  Prints the character using the new random color.
5.  Calls `fflush(stdout)` to ensure the change is displayed immediately.
6.  Pauses for a very short duration (`usleep`) to control the animation speed.

```mermaid
graph TD
    J[Start Animation Loop] --> K{"Infinite `while(1)` loop"};
    K --> L[Pick random character position from array];
    L --> M[Pick random color];
    M --> N["Move cursor to character's (row, col)"];
    N --> O["Print character with new color"];
    O --> P["Flush output buffer to draw immediately"];
    P --> Q[Wait for a short delay];
    Q --> K;
```

### 3.3. Graceful Exit (`handle_exit`)

When the user presses `Ctrl+C`, the operating system sends the `SIGINT` signal to the program. The registered `handle_exit` function is immediately executed. It prints the escape codes to show the cursor (`\033[?25h`) and reset all text formatting (`\033[0m`), ensuring the user's terminal is returned to a usable state.

## 4. Suggestions for Modification and Extension

This program serves as an excellent foundation for more advanced terminal graphics. Here are some ideas for extending its functionality:

#### 4.1. "Matrix" Digital Rain Effect
Instead of randomly coloring static text, you could create the classic "Matrix" rain effect.
*   **Logic**: Create a data structure for each column of the terminal. Each column would have a "stream" of characters moving downwards.
*   **Animation**: In each animation frame, you would advance each stream downwards, changing the character at the "head" of the stream to a bright color and fading the characters behind it to darker shades of green before they disappear.

#### 4.2. Fade-In Text
Before the main animation starts, you could make the initial text appear more dynamically.
*   **Logic**: In the initial drawing loop, instead of just printing the character with `putchar()`, you could print it, `fflush(stdout)`, and then `usleep()` for a short duration.
*   **Effect**: This would cause the text to be "typed" out on the screen character by character, creating a nice introductory effect.

#### 4.3. Refactoring for Clarity
As the program grows, you can improve its structure by breaking the logic into more functions.
```c
void setup_terminal();      // Hides cursor, clears screen, sets up signal handler.
int draw_initial_text(const char* text, CharPos* positions); // Draws text and populates the positions array.
void run_animation_loop(CharPos* positions, int count); // Contains the main while(1) loop.
void cleanup_terminal();    // Restores cursor and color.
```
This makes `main` much cleaner and the overall program easier to read and maintain.

#### 4.4. Add More Colors and Styles
You can expand the `colors` array to include more options, such as background colors or text styles like bold (`\033[1m`) and underline (`\033[4m`). You could then randomly select a style in addition to a color for more visual variety.
