#ifndef PLANNER_ERROR_H
#define PLANNER_ERROR_H

#include <stdexcept>

// Reports invalid input, missing tasks, and file errors without ending the menu.
class PlannerError : public std::runtime_error
{
public:
    explicit PlannerError(const std::string& message);
};

#endif
