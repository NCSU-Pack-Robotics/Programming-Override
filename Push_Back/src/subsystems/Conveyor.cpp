#include "Conveyor.hpp"

#include "ports.hpp"

void Conveyor::initialize() {
    conveyor_motor = std::make_unique<pros::Motor>(Ports::CONVEYOR_MOTOR_PORT, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
    conveyor_motor->tare_position();
    conveyor_motor->move_velocity(0);
    braking = false;
}

void Conveyor::periodic() {

    if (braking) {
        brake_now();
        // return because nothing after this matters if it is braking.
        return;
    } else {
        conveyor_motor->set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    }

    switch (drive_type) {
    case Constants::DriveType::POWER: {
            conveyor_motor->move(conveyor_power);
            break;
    }
    case Constants::DriveType::VOLTAGE: {
            conveyor_motor->move_voltage(conveyor_voltage);
            break;
    }
    }
}

void Conveyor::disabled_periodic() {

}

void Conveyor::shutdown() {
    brake_now();
}

void Conveyor::set_voltage(int32_t voltage) {
    conveyor_voltage = std::clamp(voltage, INT32_C(-12000), INT32_C(12000));

    drive_type = Constants::DriveType::VOLTAGE;
}

void Conveyor::set_drive_power(int32_t power) {
    conveyor_power = std::clamp(power, INT32_C(-127), INT32_C(127));

    drive_type = Constants::DriveType::POWER;
}

bool Conveyor::set_braking(const bool braking) {
    // Don't need to do anything if its already in the right mode
    if (braking == this->braking) return braking;
    bool old = this->braking;

    this->braking = braking;
    return old;
}

void Conveyor::brake_now() {
    conveyor_motor->set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    conveyor_voltage = 0;
    conveyor_power = 0;
    conveyor_motor->brake();
}

int32_t Conveyor::get_degrees() {
    return conveyor_motor->get_position();
}
