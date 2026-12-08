#include "StartLiftingDown.hpp"

#include "Config.hpp"
#include "architecture/AbstractSubsystem.hpp"
#include "subsystems/Lift.hpp"

void StartLiftingDown::execute()
{
    auto& lift = AbstractSubsystem::get_instance<Lift>();
    lift.curr_speed = Constants::Controller::MotorSpeeds::LIFT_DOWN;
    lift.set_target(lift.get_target() + lift.curr_speed);
    lift.speed_counter = 0;
}
