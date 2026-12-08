#include "Lift.hpp"

#include <algorithm>

void Lift::initialize() {
    lift_motors.tare_position();
    lift_motors.move_velocity(0);
    lift_rot_sensor.reset_position();
    braking = false;
    mode = Mode::Stopped;
    manual_direction = 0;
    manual_limit_hold = false;
    lift_motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
}

void Lift::periodic() {
    if (braking) {
        brake_now();
        return;
    }

    const int32_t position = lift_rot_sensor.get_position();
    double voltage = 0.0;

    if (mode == Mode::Manual && manual_direction != 0) {
        // Latch at a travel limit until the driver releases or reverses.
        // Otherwise gravity can restart the full-voltage command below the limit.
        if (manual_limit_hold ||
            (position >= LIFT_TOP && manual_direction > 0) ||
            (position <= LIFT_BOTTOM && manual_direction < 0)) {
            if (!manual_limit_hold) {
                lift_motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
                lift_motors.brake();
                manual_limit_hold = true;
            }
            return;
        }

        const double ramp = std::min(
            1.0, (pros::millis() - ramp_started_ms) / 250.0);
        // Ramp from 50% to 100% voltage over 250 ms.
        voltage = manual_direction * (6000.0 + 6000.0 * ramp);
    } else if (mode == Mode::Position) {
        // 2 percent/degree = 2.4 millivolts/centidegree.
        voltage = std::clamp(
            2.4 * (lift_target - position), -9600.0, 9600.0);
    }

    if ((position >= LIFT_TOP && voltage > 0) ||
        (position <= LIFT_BOTTOM && voltage < 0)) {
        voltage = 0;
    }

    lift_motors.move_voltage(static_cast<int32_t>(voltage));
}

void Lift::disabled_periodic() {

}

int32_t Lift::get_position() const
{
    return lift_rot_sensor.get_position();
}

void Lift::shutdown() {
    brake_now();
}

void Lift::set_manual_direction(int direction) {
    direction = std::clamp(direction, -1, 1);
    if (mode != Mode::Manual || direction != manual_direction) {
        ramp_started_ms = pros::millis();
        manual_limit_hold = false;
        lift_motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    }

    manual_direction = direction;
    mode = Mode::Manual;
    braking = false;
}

void Lift::set_target(int32_t centidegrees)
{
    lift_target = std::clamp(centidegrees, LIFT_BOTTOM, LIFT_TOP);
    mode = Mode::Position;
    manual_limit_hold = false;
    braking = false;
    lift_motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
}

int32_t Lift::get_target() const
{
    return lift_target;
}

bool Lift::set_braking(const bool braking) {
    // Don't need to do anything if its already in the right mode
    if (braking == this->braking) return braking;
    bool old = this->braking;

    this->braking = braking;
    return old;
}

void Lift::brake_now() {
    mode = Mode::Stopped;
    manual_direction = 0;
    manual_limit_hold = false;
    lift_motors.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    lift_voltage = 0;
    lift_power = 0;
    lift_motors.brake();
}
