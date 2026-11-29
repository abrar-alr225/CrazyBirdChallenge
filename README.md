# Crazy Bird Challenge

## Project Information
- Course: Programming II
- Semester Project 2
- Language: C++
- Library: raylib 6.2
- Software: Visual Studio

This project was completed individually with my
professor's approval.

## About My Game
Crazy Bird Challenge is a slingshot game where the
player launches a bird towards different targets.

I chose a night theme with stars, a moon and soft
colours for the game's design.

## Game Rules
The game contains five breakable blocks and three
targets. The player has three attempts to destroy
all the targets.

- Each block gives 10 points.
- Each target gives 100 points.
- Destroy all three targets to win.
- The player loses if targets remain after the
final shot ends.

## Controls
- Enter: Start the game
- Left mouse button: Drag and release the bird
- Space: Use the speed boost
- P: Pause or resume
- R: Reset and return to the title screen
- Esc: Exit the game

## Classes Used
- GameObject: Abstract parent class.
- Bird: Handles the bird's position and movement.
- Block: Handles breakable blocks.
- Target: Handles the targets.
- Slingshot: Handles aiming and launching.
- Level: Manages objects and collisions.
- Game: Controls the score, attempts and game states.

The project uses encapsulation, inheritance,
polymorphism and abstraction.

The Level class uses new to create objects and
delete to release their memory.

## Game Settings
The GameConfig structure stores the following values:

| Setting | Value |
|---|---|
| Gravity | 400 |
| Launch strength | 8 |
| Maximum pull | 100 |
| Bird radius | 16 |
| Attempts | 3 |
| Shot timeout | 5 seconds |

## Stage 2 - Speed Boost
For Stage 2, I added a speed boost ability.

Pressing Space while the bird is flying increases
its horizontal speed.

The boost can only be used once per game, so the
player needs to decide when to use it.

Resetting the game makes the boost available again.

## How to Run
1. Install raylib 6.2 for Windows.
2. Open Project2.slnx in Visual Studio.
3. Set the raylib include and library paths.
4. Select Release and x64.
5. Build and run the project.

## Testing
During development, I tested:

- Aiming and launching
- Bird movement and gravity
- Block and target collisions
- Score and attempts
- Winning and losing
- Pause and resume
- Reset
- Speed boost

I successfully completed the game with a score
of 300 points.

## Known Issues
No major issues were found during my gameplay
tests. Aiming may take some practice.

## Development Resources and Credits
I used the Programming II course materials as a
reference during this project.

I also used ChatGPT for help with parts of the
code and fixing errors when I got stuck.

I tested the game in Visual Studio and used
Git and GitHub to save my development progress.

The graphics were made using simple raylib shapes.