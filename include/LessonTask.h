#ifndef LESSON_TASK_H
#define LESSON_TASK_H

#include "Task.h"

// A lesson is a single study session with an estimated duration.
class LessonTask : public Task
{
private:
    int minutes_;

public:
    LessonTask(int id, std::string title, std::string subject,
               std::string due, int minutes, bool complete = false);
    std::string type() const override;
    int plannedMinutes() const override;
    int sessions() const override;
    int minutesPerSession() const override;
};

#endif
