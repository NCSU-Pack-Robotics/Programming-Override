#include "Claw.hpp"

void Claw::initialize()
{

}

void Claw::toggle()
{
    is_open = !is_open;
    claw_piston.set_value(is_open);
}

void Claw::set_claw_pos(ClawPos new_pos)
{
    cur_pos = new_pos;
}

void Claw::periodic()
{
    //TODO: There may need to be a correction factor based on the arms current angle.
    double new_vel = claw_PID.calculate(static_cast<double>(cur_pos) - claw_motor.get_position()/gear_ratio);
    if (std::fabs(new_vel) > 10)
    {
        claw_motor.move_velocity(new_vel);
    } 
    else if (std::fabs(claw_motor.get_actual_velocity()) > 1) 
    {
        claw_motor.brake();
    }
}

void Claw::disabled_periodic()
{

}

void Claw::shutdown()
{

}