#ifndef PROJECT_TASK_H
#define PROJECT_TASK_H

#include "Task.h"

// A project is planned as multiple study sessions of equal estimated length.
class ProjectTask : public Task
{
private:
    int sessions_;
    int minutes_;

public:
    ProjectTask(int id, std::string title, std::string subject,
                std::string due, int sessions, int minutes, bool complete = false);
    std::string type() const override;
    int plannedMinutes() const override;
    int sessions() const override;
    int minutesPerSession() const override;
};

#endif
