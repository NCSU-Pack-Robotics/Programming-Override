#include "DriverControlScheduler.hpp"

#include "ButtonMappings.hpp"
#include "commands/instant/StopLifting.hpp"

DriverControlScheduler::DriverControlScheduler() : ParallelCommand({}){
}

bool DriverControlScheduler::is_complete() {
    return false;
}

void DriverControlScheduler::initialize() {
    // TODO: remove when better system is implemented, see issue #29
    drivetrain.set_reversing(false);
    add_command(std::make_unique<StopLifting>()); // stop in progress lift targets in case they exist
}

int32_t DriverControlScheduler::scale_power(const int32_t power, double scaling_factor) {
    // https://www.desmos.com/calculator/0u4m43rwti
    scaling_factor = std::clamp(scaling_factor, 0.0, 400.0);
    int32_t scaled_power = std::abs(power) * std::exp((scaling_factor / 100 * std::log(127) / 127) * (std::abs(power) - 127));
    // Needed because exponential function cannot produce negative numbers
    return power < 0 ? -scaled_power : scaled_power;
}

int32_t DriverControlScheduler::scale_power_for_lift_height(const int32_t power)
{
    float l = lift.get_position() / static_cast<double>(Lift::LIFT_TOP);

    static constexpr float p = 3.3;
    static constexpr float m = 0.4;
    static constexpr float q = 0.3;

    const float a = std::pow(
        std::max(0.0f, (l - 0.4f) / 0.6f), q);

    return power * (1 - 0.3f * a) * (1 - 0.8f * a *
        (1 - std::pow(std::abs(power) / 127.0f, p - 1)));
}

int32_t cutoff_power(const int32_t power, int32_t cutoff)
{
    return abs(power) > cutoff ? power : 0;
}

void DriverControlScheduler::periodic() {

    const int32_t left_power = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    const int32_t right_power = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

    int32_t left_power_scaled = scale_power(left_power, Constants::Controller::INPUT_SCALING_FACTOR);
    int32_t right_power_scaled = scale_power(right_power, Constants::Controller::INPUT_SCALING_FACTOR);
    left_power_scaled = scale_power_for_lift_height(left_power_scaled);
    right_power_scaled = scale_power_for_lift_height(right_power_scaled);

    if (abs(left_power_scaled) > 1 || abs(right_power_scaled) > 1) {
        drivetrain.set_drive_power(left_power_scaled, right_power_scaled);
        drivetrain.set_braking(false);
    } else
    {
        drivetrain.set_drive_power(0,0);
    }

    for (auto &[button, command] : BINDS) {
        // controller state for this tick
        const bool new_controller_state = controller.get_digital(button);

        if (command[0].has_value() && controller.get_digital_new_press(button)) { // button just pressed
            this->add_command(command[0].value()());
        } else if (command[1].has_value() && controller.get_digital(button)) { // button down but not just pressed
            this->add_command(command[1].value()());
        } else if (command[2].has_value() && !new_controller_state && controller_state[button]) { // if the button isn't pressed this tick and it was pressed last tick
            this->add_command(command[2].value()());
        }

        // update actual map
        controller_state[button] = new_controller_state;
    }
    ParallelCommand::periodic();
}

void DriverControlScheduler::shutdown() {
    // Does nothing
}
