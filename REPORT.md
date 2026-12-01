# Implementation report and demo guide

## Design

The player links words around four sides of three letters. Free play encourages experimentation. Three-word relay changes the decision after each accepted word. The player has to balance covering unused letters against leaving a useful connector for the next turn. Invalid attempts leave the score and board intact. The opening puzzle stays the same for instruction and testing. Generated puzzles offer replay after the opening round.

## What runs in MIPS

| Component | Implementation decision | What to demonstrate |
|---|---|---|
| Game loop, input and scoring | Graphical Run I/O requests one character per read. Slash commands use a longer read. The terminal accepts a line of selections and validates each letter. Live MMIO accepts literal letters, Enter and Backspace. The MMIO path polls the receiver-ready bit at 0xffff0000 and reads a byte at 0xffff0004. Both paths feed the same validation and commit logic. The game checks for a win before enforcing the relay limit. | Type A, L, then minus in graphical Run I/O. Show the edited draft. Compare an invalid word with an accepted one. |
| Rule checks | A board index runs from 0 to 11. Integer division by three gives the side. A valid letter sets bit `1 << index` in `usedLetters`. A win is a mask equal to 4095. | After SNOWFLAKE, read out the unused C, I and P. Explain why a repeated letter sets the same bit. |
| Dictionary and generation | A 26-entry table points into the sorted word file. The generator chooses linked words, requires exactly twelve distinct letters, and builds a conflict mask for every letter. Recursive backtracking puts three letters on each side without placing adjacent letters from either witness word together. The stack preserves search state. | Use /NEXT. Explain why twelve distinct letters alone would not guarantee a solvable placement. |
| Bitmap and feedback | A 512 × 512 buffer stores one 32-bit color per pixel. Another buffer holds a completed frame. The renderer updates changed display pixels, draws indexed paths with integer line stepping, and distinguishes a draft from the accepted word. MIDI cues use syscall 31. | Show a purple draft, red accepted paths, a blue connector, a recoverable error and the winning star. The game starts with MIDI cues enabled. |

## Implementation challenges and fixes

**A single playable entry.** The starting branch included a reference to missing `project.asm`, a console game and a graphics demo with sample state. The playable entry includes the real dictionary, game logic, renderer and input modules. The demo uses the same renderer with separate sample data.

**Moving from a drawn example to a live game.** The board generator writes the 12 bytes the graphics routine reads. Once a word passes every check, the game reconstructs its indices and records its ending letter. Failed attempts preserve the accepted path, count and coverage. Runtime buffers for the last word and draft each have space for the maximum legal word and its terminator.

**Rendering and file I/O compete for memory.** The bitmap starts at MARS’s static display base. Two complete frames consume 2 MiB. A 1,500,001-byte dictionary buffer accommodates the supplied 1,327,368-byte file and terminator. The loader checks length and reports a missing or oversized file. Launching from the project directory makes its relative filename work.

**A timeout must still yield a solvable game.** After the generator’s bounded attempts, it places the known opening pair and returns both witness pointers. The hint uses the stored words, including on the fallback. Alternate chains remain legal. A clue for the opening route identifies when a fresh board is needed.

## Tests and evidence

The regression script runs real MARS 4.5 assembly. It uses independent Python logic only as a test oracle for generated boards. No Python is needed to play.

| Test | Observed result |
|---|---|
| Empty and two-letter entries, 15 and 16 characters, off-board letters, neighboring letters from the same side, a broken connector and an absent word | Appropriate validation messages. A legal-length nonword reaches dictionary validation. Rejected entries preserve progress. |
| Lowercase input, repeated delete, draft selection, delete and resubmit, the 16th selection, and restart | Case normalizes. An empty delete is safe. ALE can be assembled and accepted. Overflow is rejected. RR restores the opening state. |
| SNOWFLAKE → ECLIPSE | Nine letters used after the first word. The second clears the board. An extra word after the win is ignored. |
| Relay on last turn | SNOWFLAKE → EWE → ECLIPSE wins on turn three. ALE → EWE → EWE loses on turn three. Further input cannot score until a new attempt. |
| Three freshly generated boards in one session | An independent solver checked all four side groups and found two linked words for each. The running game accepted each solution. |
| Forced generator retry exhaustion and simulated MMIO input | A deliberately unusable candidate pool selected the known solvable fallback. Writing a lowercase selection byte to the simulated receiver produced the expected uppercase command byte. |
| Alternate entry, standalone demo, missing dictionary, bitmap and audio toggle | The alternate entry finished the opening board. The demo opened and quit. A missing word file produced a readable error. A framebuffer check found the gold star at the center after a win. The MIDI toggle executed on and off. |

The supplied demo video uses actual framebuffer captures and console output from MARS. It has captions and no audio. The physical MMIO keyboard window and audible MIDI playback still need a check on the class presentation machine. Twelve edge masks preserve every accepted connection until restart. Rankings last for the current session.

## Live presentation and video plan

| Time | Action | Explain |
|---|---|---|
| 0:00–0:35 | Show the opening board and type /HELP. | Point out the four sides, goal, chaining rule and two-word target. |
| 0:35–1:10 | Build ALE one letter at a time. Submit, try I, then W and delete W. | Show the draft and error feedback. E and I share a side. The rejected I leaves E ready for W. |
| 1:10–1:55 | Use /RR, /HINT, then type SNOWFLAKE and press Enter. At the E prompt type CLIPSE and press Enter. | The hint gives only a first letter and length. Read the three missing letters after the first word. Show the star. |
| 1:55–2:30 | Use /RELAY. Submit ALE, then add WE and submit twice. Use /RR to restart. | Demonstrate the loss condition and deterministic restart. Contrast the third-turn win test in the report. |
| 2:30–3:10 | Type /NEXT and show a clue on the new board. | Explain the conflict masks, side capacities and backtracking. |
| 3:10–4:00 | Show the test results and the contribution table. | Each person explains a design decision, an edge case, and the source of the code they discuss. |

## Contributions and external resources

The original repository README assigned the roles below. Each member should verify their actual contribution and name the changes they personally implemented, reviewed or tested before submitting.

| Team member | Original project responsibility | Rehearsal question |
|---|---|---|
| Eadan Lachover | Input, main loop, integration and testing | How can a typed word and an MMIO draft share the same rules? Which fields can change only after validation? |
| Elise Morhack | Validation, used letters, win and par logic | How do integer division and a 12-bit mask enforce two different rules? |
| Riggs McLeod | Dictionary and puzzle generation | Why use backtracking, and how does the retry limit preserve playability? |
| Connor Burley | Graphics and bitmap rendering | How does a board index become a pixel address? Why draw only changed display pixels? |

**Revision attribution.** The team repository supplied the dictionary, generator, validation routines, board renderer and earlier main loop. This assisted revision connected them and added the shared input flow, relay mode, hints, round transitions, differential display updates, MIDI cues, tests and supporting materials. The team should describe the assistance accurately and follow the course’s disclosure requirements.

**Sources.** Game concept and base rules come from [The New York Times Letter Boxed](https://www.nytimes.com/puzzles/letter-boxed). The starting assembly and word file came from the [team repository at e0f3e64](https://github.com/mrm0237/letterboxed_group/tree/e0f3e648c042a08c0d5d2afc0a97bbc5c0afaa79). The repository does not document the upstream origin of the word list. The teammate who imported it should add that citation if known. The simulator, system calls and device tools come from [MARS 4.5](https://github.com/dpetersanderson/MARS).


## Bonus implementation and evidence

The bonus edition adds the Cloud Harbor sprite scene and a short flight animation to MARS. Accepted words, errors, selections, deletions, wins and losses have distinct audio cues. The PS1 and DOS ports share three solvable arenas, a graphical cursor, editing, word validation, a three-turn relay and replay. Each platform uses its own video, input and audio hardware interface. The original MARS build retains generated boards. See [the bonus guide](bonus/README.md) for design details, build commands, the distinction between handwritten assembly and compiled C, and twelve verified emulator checkpoints per port. The bonus demonstration video includes gameplay and captured emulator sound.
