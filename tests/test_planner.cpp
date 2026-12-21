/*
    Independent unit tests for StudyNest's task model and file-backed planner.
    Run this executable separately from the interactive program.
*/
#include "Planner.h"
#include "LessonTask.h"
#include "ProjectTask.h"
#include "PlannerError.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <functional>
#include <memory>

namespace
{
    int passed = 0;

    void check(bool condition, const std::string& name)
    {
        if (!condition)
            throw std::runtime_error("FAIL: " + name);
        ++passed;
        std::cout << "PASS: " << name << '\n';
    }

    void expectError(const std::function<void()>& action, const std::string& name)
    {
        bool caught = false;
        try { action(); }
        catch (const PlannerError&) { caught = true; }
        check(caught, name);
    }

    struct TestFile
    {
        std::string path;
        explicit TestFile(std::string name) : path(std::move(name))
        {
            std::filesystem::remove(path);
            std::filesystem::remove(path + ".tmp");
        }
        ~TestFile()
        {
            std::error_code ec;
            std::filesystem::remove(path, ec);
            std::filesystem::remove(path + ".tmp", ec);
        }
    };
}

int main()
{
    try
    {
        std::unique_ptr<Task> lesson = std::make_unique<LessonTask>(1, "Fractions", "Math", "2026-12-21", 30);
        std::unique_ptr<Task> project = std::make_unique<ProjectTask>(2, "Solar model", "Science", "2026-12-23", 3, 40);
        check(lesson->plannedMinutes() == 30, "Virtual lesson estimate");
        check(project->plannedMinutes() == 120, "Virtual project estimate");
        check(Task::validDate("2028-02-29"), "Valid leap date");
        check(!Task::validDate("2026-02-29"), "Reject impossible date");
        check(!Task::validDate("2026-13-01"), "Reject invalid month");
        expectError([] { LessonTask t(1, "Lesson", "Math", "2026-12-21", 0); }, "Reject zero minutes");
        expectError([] { ProjectTask t(1, "Project", "Art", "2026-12-21", -1, 30); }, "Reject invalid session count");
        expectError([] { LessonTask t(1, " ", "Math", "2026-12-21", 20); }, "Reject blank title");
        expectError([] { LessonTask t(1, "Lesson", "Math", "2026-04-31", 20); }, "Reject impossible due date");

        TestFile file("studynest_unit_test_data.txt");
        Planner planner(file.path);
        planner.load();
        check(planner.count() == 0, "Missing file starts empty");
        check(planner.addLesson("Fractions practice", "Math", "2026-12-22", 30) == 1, "First task ID");
        check(planner.addProject("Model \"Earth\"", "Science", "2026-12-21", 3, 40) == 2, "Second task ID");
        check(planner.pendingMinutes() == 150, "Pending workload total");
        check(planner.orderedTasks().front()->id() == 2, "Tasks ordered by due date");
        planner.markComplete(1);
        check(planner.completedCount() == 1, "Completion updates progress");
        check(planner.pendingMinutes() == 120, "Completed tasks excluded from workload");
        expectError([&] { planner.markComplete(1); }, "Reject repeated completion");
        expectError([&] { planner.markComplete(999); }, "Reject nonexistent ID");

        Planner reloaded(file.path);
        reloaded.load();
        check(reloaded.count() == 2, "Records survive reload");
        check(reloaded.find(1).complete(), "Completion survives reload");
        check(reloaded.find(2).type() == "PROJECT" && reloaded.find(2).plannedMinutes() == 120,
              "Derived type and behavior survive reload");
        check(reloaded.find(2).title() == "Model \"Earth\"", "Quoted title round trip");
        check(reloaded.addLesson("Reading", "English", "2026-12-23", 25) == 3, "New ID follows persisted IDs");

        TestFile malformed("studynest_unit_test_bad.txt");
        { std::ofstream bad(malformed.path); bad << "INVALID RECORD\n"; }
        Planner broken(malformed.path);
        expectError([&] { broken.load(); }, "Reject malformed database");
        TestFile duplicate("studynest_unit_test_duplicate.txt");
        { std::ofstream out(duplicate.path); out << "LESSON 1 \"A\" \"Math\" \"2026-12-21\" 0 1 30\nLESSON 1 \"B\" \"Math\" \"2026-12-21\" 0 1 20\n"; }
        Planner duplicates(duplicate.path);
        expectError([&] { duplicates.load(); }, "Reject duplicate persisted ID");

        Planner unavailable("no_such_directory_studynest_7618/data.txt");
        expectError([&] { unavailable.addLesson("Test", "Math", "2026-12-21", 30); }, "Report file write failure");
        check(unavailable.count() == 0, "Failed save rolls back in-memory task");

        std::cout << "\n" << passed << " unit tests passed.\n";
        return 0;
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
