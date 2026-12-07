#include "Claw.hpp"

void Claw::initialize()
{
    claw_motor.set_brake_mode(pros::motor_brake_mode_e_t::E_MOTOR_BRAKE_HOLD);
    claw_motor.set_encoder_units(pros::motor_encoder_units_e_t::E_MOTOR_ENCODER_DEGREES);
    claw_piston.set_value(is_open);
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

Claw::ClawPos Claw::get_current_pos(){
    return cur_pos;
}

void Claw::periodic()
{
    //Calculates the new velocity for the claw.
    double new_vel = claw_PID.calculate(ClawPosList[cur_pos] - claw_motor.get_position()/gear_ratio);
    //Move the claw, unless the velocity is low enough then stop the claw.
    if (std::fabs(new_vel) > 1)
    {
        claw_motor.move_velocity(new_vel);
    } 
    else if (std::fabs(claw_motor.get_actual_velocity()) > 1) 
    {
        claw_motor.brake();
    }
    pros::screen::print(pros::E_TEXT_MEDIUM, 1, "target: %f", ClawPosList[cur_pos]);
}

void Claw::disabled_periodic()
{

}

void Claw::shutdown()
{

}