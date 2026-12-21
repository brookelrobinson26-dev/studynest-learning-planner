#include "ProjectTask.h"
#include "PlannerError.h"
#include <utility>

ProjectTask::ProjectTask(int id, std::string title, std::string subject,
                         std::string due, int sessions, int minutes, bool complete)
    : Task(id, std::move(title), std::move(subject), std::move(due), complete),
      sessions_(sessions), minutes_(minutes)
{
    if (sessions_ < 1 || sessions_ > 365)
        throw PlannerError("Project sessions must be between 1 and 365.");
    if (minutes_ < 1 || minutes_ > 1440)
        throw PlannerError("Minutes per session must be between 1 and 1440.");
}

std::string ProjectTask::type() const { return "PROJECT"; }

// This override differs from LessonTask: the estimate includes every session.
int ProjectTask::plannedMinutes() const { return sessions_ * minutes_; }
int ProjectTask::sessions() const { return sessions_; }
int ProjectTask::minutesPerSession() const { return minutes_; }
