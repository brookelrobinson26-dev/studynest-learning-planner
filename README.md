# StudyNest Planner

## Description

StudyNest is an offline C++17 learning planner for students and homeschooling families. It addresses the difficulty of balancing assignments, lessons and longer projects across a busy schedule. Instead of keeping separate lists or guessing how long activities will take, learners can organize tasks by due date, estimate their workload, and track completion in one place.

The app combines a simple console menu, a persistent text-file database, object-oriented design and validation. Its distinctive feature is polymorphic time estimation: a lesson has one duration, while a project combines multiple study sessions. This project demonstrates inheritance, virtual functions, smart pointers, custom exceptions, file input/output and testing.

## Features

- Add individual lessons or multi-session projects.
- View the learning plan, with incomplete tasks first and due dates in order.
- Mark tasks complete using unique numerical IDs.
- Calculate pending study time and see a progress summary.
- Automatically save changes and restore them after restarting.
- Recover from invalid input with useful error messages.

## Installation

1. Install a C++17-compatible compiler, such as GCC (g++).
2. Download or clone the repository, then open a terminal in its root directory.
3. Compile all six implementation files from the root directory.

**Windows PowerShell (g++):**

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Task.cpp src/LessonTask.cpp src/ProjectTask.cpp src/Planner.cpp src/PlannerError.cpp src/main.cpp -o studynest.exe
.\studynest.exe
```

**Linux/macOS (g++):**

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Task.cpp src/LessonTask.cpp src/ProjectTask.cpp src/Planner.cpp src/PlannerError.cpp src/main.cpp -o studynest
./studynest
```

StudyNest is a locally run application, not a hosted website. The build and run commands above launch the application.

## Mockup

![Actual StudyNest terminal output displaying a learning plan](assets/images/screenshot.png)

![Saved learning plan after restarting the application](assets/images/restart.png)

The screenshots reproduce output captured from an actual execution of the application. See the [demo transcript](docs/demo-transcript.txt).

## Usage

1. Launch the program.
2. Select **1** to add a lesson. Enter a title, subject, due date (YYYY-MM-DD), and duration in minutes.
3. Select **2** to add a project, providing session count and minutes per session.
4. Select **3** to view your plan.
5. Select **4** to mark a task complete by ID.
6. Select **5** to view progress and remaining estimated minutes.
7. Select **0** to exit.

For example, a 30-minute fractions lesson and a science project containing three 40-minute sessions produce 150 pending minutes. Completing the lesson reduces pending time to 120 minutes.

Changes persist in `study_tasks.txt` in the current directory. A fictional sample file is included in `data/sample_tasks.txt`. To experiment without modifying that sample, copy it to a different path and pass that path when launching the program, for example:

```powershell
Copy-Item data/sample_tasks.txt demo_tasks.txt
.\studynest.exe demo_tasks.txt
```

## Project structure

- `include/`: class declarations and interfaces.
- `src/`: class implementations and interactive main program.
- `data/`: fictional sample tasks.
- `tests/`: automated unit tests.
- `assets/images/`: application screenshots.
- `docs/`: process documentation, publishing guide and test results.

## Tests

Compile the test program separately from the menu program:

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Task.cpp src/LessonTask.cpp src/ProjectTask.cpp src/Planner.cpp src/PlannerError.cpp tests/test_planner.cpp -o studynest_tests.exe
.\studynest_tests.exe
```

On Linux/macOS, replace the output filename with `studynest_tests` and run `./studynest_tests`.

27 unit tests passed using GCC in the development environment. Coverage includes virtual time calculations, date and duration validation, unique IDs, ordering, completion, file persistence, malformed records and failed saves. An interactive end-to-end test also passed. See [test results](docs/test-results.txt).

## Development process

The implementation was developed in stages: planning, task class hierarchy, persistence, interactive menu, testing and documentation. See [process notes](docs/PROCESS.md) and the [project board checklist](docs/PROJECT_BOARD.md).

Future improvements could include a weekly calendar, recurring lessons, filtering by subject, and CSV progress exports.

## Credits

Individual CS211 project prepared for Brooke Robinson, University of Silicon Valley. Development assistance: ChatGPT. The code and presentation should be reviewed, tested and personalized by the student before submission. No third-party assets or external C++ dependencies are used.

## License

No open-source license has been selected. The repository owner may choose a license before or after publication; public visibility alone does not grant permission to reuse the code.
