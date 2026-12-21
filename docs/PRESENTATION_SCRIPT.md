# StudyNest Planner — presentation speaking guide

Personalize this guide after running the application yourself. Do not claim you personally completed any step you have not performed. Replace the GitHub URL placeholder with your real repository URL.

## Slide 1 — Project Title
Introduce yourself and StudyNest Planner, an offline C++ learning planner.

## Slide 2 — Elevator pitch
Students and homeschool families juggle assignments, lessons and projects. StudyNest makes a plan from those tasks, estimates remaining study time, and remembers progress.

## Slide 3 — Concept
Explain how planning schoolwork becomes easier when different learning activities are in one place. User story: As a learner, I want to see pending tasks and remaining minutes so I can plan my study time. Show the actual public GitHub repository link after publishing.

## Slide 4 — Process
Walk through the tasks on your project board: class design, file storage, menu, validation, testing, and documentation. Explain your own work on the project. A design challenge worth examining: a text file cannot remember a C++ object's derived type unless it stores a type tag. Records use LESSON or PROJECT so Planner rebuilds the appropriate object and virtual calculations still work after restart. Re-run the demo and describe a specific challenge you personally encountered and how you resolved it. Explain what your own commits show. The assisted development build passed 27 unit tests.

## Slide 5 — Class Diagram
Task contains shared information and declares a virtual plannedMinutes function. LessonTask returns one duration; ProjectTask returns sessions multiplied by minutes per session. Planner stores different derived objects through unique pointers to Task. The virtual method chooses the correct calculation at runtime. Think of Task as a general recipe card: a single dish has one preparation time, while a multi-course meal has several stages.

## Slide 6 — Demo
Run the application with a clean demo text file. Add a lesson called Fractions practice, Mathematics, due 2026-12-21, 30 minutes. Add a project called Build a solar system model, Science, due 2026-12-23, 3 sessions of 40 minutes. View the plan and progress summary (150 pending minutes), mark the lesson done, view progress again (120 minutes), attempt an invalid task ID, exit, and reopen the same file to show persistence. Run the unit tests if time permits.

## Slide 7 — Directions for Future Development
Discuss a weekly view, recurring tasks, subject filters and CSV progress export. Explain how these enhancements could make scheduling even more useful.

## Recording
Use PowerPoint's recording feature or a screen recorder. Present aloud, then switch to the running console for the demo. Make sure your repository URL is correct and your own reflection is included. Export the presentation recording separately from the walkthrough video.
