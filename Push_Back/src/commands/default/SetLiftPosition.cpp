#include "SetLiftPosition.hpp"



void SetLiftPosition::initialize()
{
    lift.set_target(target_lift_pos);
}

void SetLiftPosition::periodic()
{

}

bool SetLiftPosition::is_complete()
{
    return std::abs(lift.get_position() - target_lift_pos) <= completion_lift_pos;
}

void SetLiftPosition::shutdown()
{

}
