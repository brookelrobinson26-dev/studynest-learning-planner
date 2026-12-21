#include "Planner.h"
#include "LessonTask.h"
#include "ProjectTask.h"
#include "PlannerError.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

Planner::Planner(std::string filename) : filename_(std::move(filename))
{
}

// Parse the persisted type tag and rebuild the correct derived class.
void Planner::load()
{
    std::vector<std::unique_ptr<Task>> loaded;
    std::error_code ec;
    const bool exists = std::filesystem::exists(filename_, ec);
    if (ec)
        throw PlannerError("Cannot check the planner data file.");
    if (!exists)
    {
        tasks_.clear();
        return;
    }

    std::ifstream input(filename_);
    if (!input)
        throw PlannerError("Cannot open the planner data file.");
    std::string line;
    int lineNumber = 0;
    while (std::getline(input, line))
    {
        ++lineNumber;
        if (line.empty())
            continue;

        std::istringstream row(line);
        std::string type, title, subject, due;
        int id, complete, sessions, minutes;
        char extra;
        if (!(row >> type >> id >> std::quoted(title) >> std::quoted(subject)
                >> std::quoted(due) >> complete >> sessions >> minutes) ||
            (row >> extra) || (complete != 0 && complete != 1))
            throw PlannerError("Invalid data in record " + std::to_string(lineNumber) + ".");

        for (const auto& task : loaded)
            if (task->id() == id)
                throw PlannerError("Duplicate ID in planner data file.");

        if (type == "LESSON" && sessions == 1)
            loaded.push_back(std::make_unique<LessonTask>(id, title, subject, due, minutes, complete != 0));
        else if (type == "PROJECT")
            loaded.push_back(std::make_unique<ProjectTask>(id, title, subject, due, sessions, minutes, complete != 0));
        else
            throw PlannerError("Unknown or invalid task type in record " + std::to_string(lineNumber) + ".");
    }
    if (input.bad())
        throw PlannerError("Error reading the planner data file.");

    // Only replace the current plan after every record has been validated.
    tasks_ = std::move(loaded);
}

// Rewrite the complete file safely using a temporary file, then replace it.
void Planner::save() const
{
    const std::string temporary = filename_ + ".tmp";
    std::ofstream output(temporary);
    if (!output)
        throw PlannerError("Cannot open the planner data file for writing.");

    for (const auto& task : tasks_)
        output << task->type() << ' ' << task->id() << ' '
               << std::quoted(task->title()) << ' ' << std::quoted(task->subject()) << ' '
               << std::quoted(task->due()) << ' ' << task->complete() << ' '
               << task->sessions() << ' ' << task->minutesPerSession() << '\n';

    output.close();
    if (!output)
    {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        throw PlannerError("Could not write planner data.");
    }

    std::error_code ec;
    std::filesystem::rename(temporary, filename_, ec);
    if (ec)
    {
        std::error_code ignored;
        std::filesystem::remove(temporary, ignored);
        throw PlannerError("Could not replace planner data. Previous records were preserved.");
    }
}

int Planner::nextId() const
{
    int largest = 0;
    for (const auto& task : tasks_)
        largest = std::max(largest, task->id());
    if (largest == std::numeric_limits<int>::max())
        throw PlannerError("No new task IDs are available.");
    return largest + 1;
}

int Planner::addLesson(const std::string& title, const std::string& subject,
                       const std::string& due, int minutes)
{
    const int id = nextId();
    tasks_.push_back(std::make_unique<LessonTask>(id, title, subject, due, minutes));
    try { save(); }
    catch (...) { tasks_.pop_back(); throw; }
    return id;
}

int Planner::addProject(const std::string& title, const std::string& subject,
                        const std::string& due, int sessions, int minutes)
{
    const int id = nextId();
    tasks_.push_back(std::make_unique<ProjectTask>(id, title, subject, due, sessions, minutes));
    try { save(); }
    catch (...) { tasks_.pop_back(); throw; }
    return id;
}

void Planner::markComplete(int id)
{
    for (auto& task : tasks_)
        if (task->id() == id)
        {
            if (task->complete())
                throw PlannerError("That task is already complete.");
            task->setComplete(true);
            try { save(); }
            catch (...) { task->setComplete(false); throw; }
            return;
        }
    throw PlannerError("Task ID not found.");
}

const Task& Planner::find(int id) const
{
    for (const auto& task : tasks_)
        if (task->id() == id)
            return *task;
    throw PlannerError("Task ID not found.");
}

// Sort pending tasks first, then by due date and ID.
std::vector<const Task*> Planner::orderedTasks() const
{
    std::vector<const Task*> ordered;
    for (const auto& task : tasks_)
        ordered.push_back(task.get());

    std::sort(ordered.begin(), ordered.end(), [](const Task* a, const Task* b)
    {
        if (a->complete() != b->complete())
            return !a->complete();
        if (a->due() != b->due())
            return a->due() < b->due();
        return a->id() < b->id();
    });
    return ordered;
}

std::size_t Planner::count() const { return tasks_.size(); }

std::size_t Planner::completedCount() const
{
    std::size_t count = 0;
    for (const auto& task : tasks_)
        if (task->complete())
            ++count;
    return count;
}

// Virtual dispatch chooses lesson or project calculation through a Task pointer.
long long Planner::pendingMinutes() const
{
    long long total = 0;
    for (const auto& task : tasks_)
        if (!task->complete())
            total += task->plannedMinutes();
    return total;
}
