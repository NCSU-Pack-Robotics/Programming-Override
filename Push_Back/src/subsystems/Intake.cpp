#include "Intake.hpp"

#include "ports.hpp"

void Intake::initialize() {
    intake_motor = std::make_unique<pros::Motor>(Ports::INTAKE_MOTOR_PORT, pros::v5::MotorGears::blue, pros::v5::MotorUnits::degrees);
    intake_motor->tare_position();
    intake_motor->move_velocity(0);
    braking = false;
}

void Intake::periodic() {

    if (braking) {
        brake_now();
        // return because nothing after this matters if it is braking.
        return;
    } else {
        intake_motor->set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    }

    switch (drive_type) {
    case Constants::DriveType::POWER: {
            printf("Setting power: %d\n", lift_power);
            intake_motor->move(lift_power);
            break;
    }
    case Constants::DriveType::VOLTAGE: {
            intake_motor->move_voltage(lift_voltage);
            break;
    }
    }
}

void Intake::disabled_periodic() {

}

void Intake::shutdown() {
    brake_now();
}

void Intake::set_voltage(int32_t voltage) {
    lift_voltage = std::clamp(voltage, INT32_C(-12000), INT32_C(12000));

    drive_type = Constants::DriveType::VOLTAGE;
}

void Intake::set_drive_power(int32_t power) {
    lift_power = std::clamp(power, INT32_C(-127), INT32_C(127));

    drive_type = Constants::DriveType::POWER;
}

bool Intake::set_braking(const bool braking) {
    // Don't need to do anything if its already in the right mode
    if (braking == this->braking) return braking;
    bool old = this->braking;

    this->braking = braking;
    return old;
}

void Intake::brake_now() {
    intake_motor->set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    lift_voltage = 0;
    lift_power = 0;
    intake_motor->brake();
}

int32_t Intake::get_degrees() {
    return intake_motor->get_position();
}
