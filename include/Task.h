#ifndef TASK_H
#define TASK_H

#include <string>

// Shared properties for every learning task. Derived classes supply time estimates.
class Task
{
private:
    int id_;
    std::string title_;
    std::string subject_;
    std::string due_;
    bool complete_;

public:
    Task(int id, std::string title, std::string subject,
         std::string due, bool complete = false);
    virtual ~Task() = default;

    int id() const;
    const std::string& title() const;
    const std::string& subject() const;
    const std::string& due() const;
    bool complete() const;
    void setComplete(bool value);

    virtual std::string type() const = 0;
    virtual int plannedMinutes() const = 0;
    virtual int sessions() const = 0;
    virtual int minutesPerSession() const = 0;

    // Validates a real date in YYYY-MM-DD format.
    static bool validDate(const std::string& date);
};

#endif
