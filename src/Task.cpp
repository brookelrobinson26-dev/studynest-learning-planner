#include "Task.h"
#include "PlannerError.h"
#include <cctype>
#include <utility>

namespace
{
    bool validText(const std::string& text)
    {
        return text.size() <= 80 &&
               text.find_first_not_of(" \t\r\n") != std::string::npos &&
               text.find_first_of("\t\r\n") == std::string::npos;
    }
}

// Initialize and validate properties that are common to all learning tasks.
Task::Task(int id, std::string title, std::string subject,
           std::string due, bool complete)
    : id_(id), title_(std::move(title)), subject_(std::move(subject)),
      due_(std::move(due)), complete_(complete)
{
    if (id_ <= 0)
        throw PlannerError("Task ID must be positive.");
    if (!validText(title_) || !validText(subject_))
        throw PlannerError("Title and subject must contain 1-80 characters.");
    if (!validDate(due_))
        throw PlannerError("Enter a valid date in YYYY-MM-DD format.");
}

int Task::id() const { return id_; }
const std::string& Task::title() const { return title_; }
const std::string& Task::subject() const { return subject_; }
const std::string& Task::due() const { return due_; }
bool Task::complete() const { return complete_; }
void Task::setComplete(bool value) { complete_ = value; }

// Check month length and leap years as well as date formatting.
bool Task::validDate(const std::string& date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for (std::size_t i = 0; i < date.size(); ++i)
        if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(date[i])))
            return false;

    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));
    if (year < 1 || month < 1 || month > 12 || day < 1)
        return false;

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
        days[1] = 29;
    return day <= days[month - 1];
}
