#include "StopIntaking.hpp"

#include "subsystems/Conveyor.hpp"
#include "subsystems/Intake.hpp"

StopIntaking::StopIntaking() {
}

void StopIntaking::execute() {
    auto& intake = AbstractSubsystem::get_instance<Intake>();
    auto& conveyor = AbstractSubsystem::get_instance<Conveyor>();

    intake.set_drive_power(0);
    conveyor.set_drive_power(0);
}
