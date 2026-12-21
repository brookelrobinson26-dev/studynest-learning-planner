/*
    StudyNest Planner - individual C++ project
    Date: December 20, 2026
    Interactive console and input handling.
*/
#include "Planner.h"
#include "PlannerError.h"
#include <iostream>
#include <sstream>
#include <string>

namespace
{
    // End input gracefully when the terminal is closed.
    struct InputClosed {};

    std::string prompt(const std::string& label)
    {
        std::cout << label << std::flush;
        std::string value;
        if (!std::getline(std::cin, value))
            throw InputClosed{};
        return value;
    }

    // Parse the whole input string to reject partially valid numbers.
    int number(const std::string& label)
    {
        std::istringstream stream(prompt(label));
        int result;
        char extra;
        if (!(stream >> result) || (stream >> extra))
            throw PlannerError("Please enter a whole number.");
        return result;
    }

    void menu()
    {
        std::cout << "\n==================================================\n"
                  << " STUDYNEST  |  YOUR LEARNING PLAN\n"
                  << "==================================================\n"
                  << " 1  Add lesson\n"
                  << " 2  Add project\n"
                  << " 3  View learning plan\n"
                  << " 4  Mark task complete\n"
                  << " 5  View progress summary\n"
                  << " 0  Save and exit\n"
                  << "--------------------------------------------------\n";
    }

    void add(Planner& planner, bool project)
    {
        const std::string title = prompt("Task title: ");
        const std::string subject = prompt("Subject: ");
        const std::string due = prompt("Due date (YYYY-MM-DD): ");
        int id;
        if (project)
        {
            int sessions = number("Number of sessions: ");
            int minutes = number("Minutes per session: ");
            id = planner.addProject(title, subject, due, sessions, minutes);
        }
        else
        {
            int minutes = number("Estimated minutes: ");
            id = planner.addLesson(title, subject, due, minutes);
        }
        std::cout << "[Saved] Task #" << id << " added successfully.\n";
    }

    // Display each task through a base pointer; virtual methods select its type.
    void showPlan(const Planner& planner)
    {
        std::cout << "\nLEARNING PLAN (pending tasks first, by due date)\n"
                  << "--------------------------------------------------\n";
        auto tasks = planner.orderedTasks();
        if (tasks.empty())
            std::cout << "No tasks yet. Add a lesson or project to begin.\n";
        for (const Task* task : tasks)
        {
            const std::string state = task->complete() ? "DONE" : "TODO";
            std::cout << "[" << state << "] #" << task->id() << " " << task->title()
                      << " (" << task->type() << ")\n"
                      << "       " << task->subject() << " | Due " << task->due()
                      << " | " << task->plannedMinutes() << " min\n";
        }
    }

    void showSummary(const Planner& planner)
    {
        std::cout << "\nPROGRESS SUMMARY\n"
                  << "--------------------------------------------------\n"
                  << " Total tasks:      " << planner.count() << '\n'
                  << " Completed:        " << planner.completedCount() << '\n'
                  << " Remaining:        " << planner.count() - planner.completedCount() << '\n'
                  << " Pending time:     " << planner.pendingMinutes() << " min\n";
    }
}

// The optional argument selects a different text file, useful for safe demos.
int main(int argc, char* argv[])
{
    try
    {
        Planner planner(argc > 1 ? argv[1] : "study_tasks.txt");
        planner.load();
        std::cout << "Welcome to StudyNest. Plan lessons and projects offline.\n";
        while (true)
        {
            menu();
            try
            {
                const int choice = number("Choose an action: ");
                switch (choice)
                {
                    case 1: add(planner, false); break; // Store a lesson.
                    case 2: add(planner, true); break;  // Store a project.
                    case 3: showPlan(planner); break;   // Read the learning plan.
                    case 4: // Mark a selected task complete and persist the change.
                        planner.markComplete(number("Task ID to complete: "));
                        std::cout << "[Saved] Task marked complete.\n";
                        break;
                    case 5: showSummary(planner); break; // Summarize pending work.
                    case 0:
                        std::cout << "Goodbye! Your changes are saved.\n";
                        return 0;
                    default: throw PlannerError("Choose a listed menu option.");
                }
            }
            catch (const PlannerError& error)
            {
                std::cout << "[Error] " << error.what() << '\n';
            }
        }
    }
    catch (const InputClosed&)
    {
        std::cout << "\nInput closed. Saved changes are preserved.\n";
        return 0;
    }
    catch (const PlannerError& error)
    {
        std::cerr << "[Startup error] " << error.what() << '\n';
        return 1;
    }
}
