#include "StartIntakingOut.hpp"

#include "Config.hpp"
#include "subsystems/Conveyor.hpp"
#include "subsystems/Intake.hpp"

StartIntakingOut::StartIntakingOut() {

}

void StartIntakingOut::execute() {
    auto& intake = AbstractSubsystem::get_instance<Intake>();
    auto& conveyor = AbstractSubsystem::get_instance<Conveyor>();

    intake.set_drive_power(Constants::Controller::MotorSpeeds::INTAKE_OUTWARDS);
    conveyor.set_drive_power(Constants::Controller::MotorSpeeds::INTAKE_OUTWARDS);
}
