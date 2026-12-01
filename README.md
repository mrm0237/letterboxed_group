# Letter Boxed | Twelve-letter relay

- Authored by: Connor Burley, Eadan Lachover, Riggs McLeod, Elise Morhack

Cover all twelve letters by chaining dictionary words. Each word has 3–15 letters. Consecutive letters must come from different sides, and each new word starts with the previous word’s last letter. A letter can appear again after crossing to another side. Aim for two accepted words.

## Open the graphical game on a Mac

1. Download and extract this repository. Open Terminal in the extracted folder. Put your MARS 4.5 JAR beside `Play.command` or in Downloads. Open `Play.command` from the extracted folder. You can also open Terminal in that folder and run `sh Play.command`.
2. In MARS, open **File → Open → main.asm**. Use the default memory configuration, enable pseudo-instructions, and turn off **Assemble all files in directory**, **Delayed branching**, and **Popup dialog for input syscalls**. Set the run speed to its maximum and choose **Run → Assemble**.
3. Open **Tools → Bitmap Display**. Set both unit dimensions to **1**, both display dimensions to **512**, and the base to **0x10010000 (static data)**. Click **Connect to MIPS**, then **Run → Go** in the main window. The game draws the board automatically and enables its MIDI sound effects at startup.
4. Click in the **Run I/O** pane. When the prompt appears, type **A**, **L**, then **E**, watching each selection. Press **Enter once** to submit. The airship flies, the path turns red, and the next prompt already contains **E**. Try **I** to see a same-side rejection, then **W** to draw a new purple segment.

## Controls

| Action | Graphical Run I/O | Connected Keyboard and Display MMIO Simulator |
|---|---|---|
| Add a letter | Type its letter at the draft prompt | Type its letter in the lower keyboard pane |
| Submit the draft | Enter | Enter |
| Delete one letter | Minus key | Backspace |
| Clear the draft word | Press **1** | Press **1** |
| Restart the same board | Press **0** (zero), or type `/RR` and press Enter | Escape, then `/RR` in Run I/O |
| Show all commands | Type `/HELP` and press Enter | Escape, then `/HELP` in Run I/O |

The bitmap shows instructions for the active input mode. To start with the MMIO keyboard, connect it to MIPS after assembly and before **Go**. If you connect it later, enter `/KEYS` in Run I/O. Both input methods update the same draft. Run I/O shows the draft while the MMIO keyboard is active. The `/VIEW` and `/SOUND` commands toggle features that start enabled. If you connect the Bitmap Display after the game starts, toggle `/VIEW` twice to repaint it.

**Terminal play.** Run `sh Play.command --console` on Mac, or launch `java -jar "/path/to/Mars4_5.jar" nc ae1 se2 console.asm` from the project directory. In this mode Return delivers the typed line. Each letter is checked in order. Use a blank line or `EE` to submit, `XX` to delete, and `RR` to restart. An illegal letter stops processing the line and preserves the legal prefix. In either Run I/O mode you can still select by position with a slash-prefixed pair, such as `/WJ` for the first top letter. W/A/S/D choose top/left/bottom/right and J/K/L choose first/middle/last.

**Errors and scoring.** An off-board letter, a move on the same side (including an immediate repeat), or a sixteenth letter is rejected before it can change the path. Submitting fewer than three letters or a word missing from the dictionary leaves the draft available to edit. Clearing a draft removes its purple path and keeps any required starting letter. Accepted words and red paths stay on the board. The carried first letter is locked. Only an accepted submission updates the red path, last word, score, and letter coverage.

Use main.asm for the repeatable opening board. Use /NEXT in the same running game to request a generated board. Every generated board has a stored two-word route. After a win, the star scales with words used and the console shows the session’s best word count. After a relay loss or win, enter /RR or /NEXT in graphical Run I/O.

## Project materials

- [Implementation report and presentation guide](REPORT.md)
- For a quick check, submit ALE on the opening board. Press minus at the carried E. The game should display START WITH E. Add WE and submit to accept EWE. Press 0 to restart, then use /NEXT to generate a board.
- The separate Letter-Boxed-Final.zip distribution contains the PlayStation and DOS bonus editions and their build instructions.
