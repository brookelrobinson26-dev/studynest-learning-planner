#ifndef PLANNER_H
#define PLANNER_H

#include "Task.h"
#include <memory>
#include <vector>
#include <string>

// Owns learning tasks, persists them in a text file, and summarizes progress.
class Planner
{
private:
    std::string filename_;
    std::vector<std::unique_ptr<Task>> tasks_;

    int nextId() const;
    void save() const;

public:
    explicit Planner(std::string filename);

    void load();
    int addLesson(const std::string& title, const std::string& subject,
                  const std::string& due, int minutes);
    int addProject(const std::string& title, const std::string& subject,
                   const std::string& due, int sessions, int minutes);
    void markComplete(int id);
    const Task& find(int id) const;
    std::vector<const Task*> orderedTasks() const;
    std::size_t count() const;
    std::size_t completedCount() const;
    long long pendingMinutes() const;
};

#endif
