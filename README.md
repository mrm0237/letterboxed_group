# Letter Boxed | Twelve-letter relay

Cover all twelve letters by chaining dictionary words. Each word has 3–15 letters. Consecutive letters must come from different sides, and each new word starts with the previous word’s last letter. A letter can appear again after crossing to another side. Aim for two accepted words.

## Bonus edition

For the new Cloud Harbor artwork and flight animation in MARS, enable `/VIEW` and submit a valid word. Enable `/SOUND` to hear selection, deletion, rejection, acceptance, win and loss cues. Native PlayStation and DOS builds, controls, assembly instructions and emulator test results are in [the bonus guide](bonus/README.md).

## Start on a Mac

1. Extract the entire ZIP. Keep the assembly files and `validwords.txt` together.
2. Place your official [MARS 4.5 JAR](https://github.com/dpetersanderson/MARS/releases) next to `Play.command` or in Downloads. Java must be installed.
3. Double-click `Play.command` for console play. If opening it from Terminal, enter the extracted project directory and run `sh Play.command`. Type a word when you see `>` and press Enter.

For the MARS graphical interface, run `sh Play.command --gui` from the project directory. Select **File → Open → main.asm**. Under **Settings**, turn off **Assemble all files in directory** and **Delayed branching**. Leave pseudo-instructions enabled and memory configuration on **Default**. Choose **Run → Assemble**, then **Run → Go**. Use the **Run I/O** panel for commands.

On Windows or Linux, open a terminal in the project directory and use `java -jar "/path/to/Mars4_5.jar" nc ae1 se2 main.asm` with your JAR location. Launching from this directory lets syscall 13 find the dictionary. `letterboxed.asm` is an alternative entry point. `graphics.asm` runs the standalone visual demo.

## See the live board

Open **Tools → Bitmap Display**. Choose **1 × 1** unit size, **512 × 512** display size, and **0x10010000 (static data)** as the base. Click **Connect to MIPS**, then type `/VIEW` in Run I/O. A dashed path shows the draft, a solid path shows the last accepted word, and filled letters show committed or currently selected letters. The console lists the unused letters. If you reconnect a blank display, toggle the view off and on to force a fresh frame.

## Controls

Commands and words accept either case. In Run I/O, press Enter after each line.

| Input | Action |
|---|---|
| A whole word | Submit it immediately. A valid word clears the current draft. |
| W/A/S/D followed by J/K/L | Choose top/left/bottom/right, then position 1/2/3. Type the pair together. WJ selects the first top letter. |
| XX / EE | Delete one draft letter / submit the draft. |
| RR / /NEXT | Retry the same board / start a generated board. |
| /BOARD / /HINT | Show score, unused letters and connector / request a starting letter and length from a known solution. |
| /RELAY / /FREE | Restart the board with a three-word limit / unlimited accepted words. Rejected words cost no turns. |
| /VIEW / /SOUND | Toggle bitmap rendering / MIDI feedback. Both start off. |
| /KEYS | Switch to the connected MARS Keyboard and Display MMIO Simulator. Type the two-key selections in its keyboard pane without Enter. Press Q there to return to Run I/O. |
| /HELP / /QUIT | Show instructions / exit. |

The first board is repeatable for teaching. Every generated board has a stored two-word route. After a win, the star scales with words used and the console shows the session’s best word count. After a relay loss or win, use RR or /NEXT.

## Project materials

- [Implementation report and presentation guide](REPORT.md)
- [Regression tests](tests/regression.py). Run `MARS_JAR=/absolute/path/to/Mars4_5.jar python3 tests/regression.py` from the project folder. `MARS_CLASSES` can instead point to the official MARS repository containing its compiled classes.
