#include "LiftAccelerate.hpp"

#include "architecture/AbstractSubsystem.hpp"
#include "subsystems/Lift.hpp"

void LiftAccelerate::execute()
{
    auto& lift = AbstractSubsystem::get_instance<Lift>();
    if (lift.speed_counter++ % 10 == 0)
    {
        uint32_t max_speed = 1000;
        double scale_factor = 2.5;
        lift.curr_speed = std::abs(lift.curr_speed * scale_factor) > max_speed
        ? max_speed * (lift.curr_speed / std::abs(lift.curr_speed))
        : lift.curr_speed * scale_factor;

        lift.set_target(lift.get_target() + lift.curr_speed);
    }
    // lift.lift_motors.move_voltage(12000);
}
