#include "LessonTask.h"
#include "PlannerError.h"
#include <utility>

LessonTask::LessonTask(int id, std::string title, std::string subject,
                       std::string due, int minutes, bool complete)
    : Task(id, std::move(title), std::move(subject), std::move(due), complete),
      minutes_(minutes)
{
    if (minutes_ < 1 || minutes_ > 1440)
        throw PlannerError("Lesson minutes must be between 1 and 1440.");
}

std::string LessonTask::type() const { return "LESSON"; }
int LessonTask::plannedMinutes() const { return minutes_; }
int LessonTask::sessions() const { return 1; }
int LessonTask::minutesPerSession() const { return minutes_; }
