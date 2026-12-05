#include "StartIntakingIn.hpp"

#include "../../Config.hpp"
#include "subsystems/Conveyor.hpp"
#include "subsystems/Intake.hpp"

StartIntakingIn::StartIntakingIn() {
}

void StartIntakingIn::execute() {
    auto& intake = AbstractSubsystem::get_instance<Intake>();
    auto& conveyor = AbstractSubsystem::get_instance<Conveyor>();

    intake.set_drive_power(Constants::Controller::MotorSpeeds::INTAKE_INWARDS);
    conveyor.set_drive_power(Constants::Controller::MotorSpeeds::INTAKE_INWARDS);
}
