#include "PlannerError.h"

PlannerError::PlannerError(const std::string& message)
    : std::runtime_error(message)
{
}
