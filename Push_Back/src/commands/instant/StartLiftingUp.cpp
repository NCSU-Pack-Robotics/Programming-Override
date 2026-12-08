#include "StartLiftingUp.hpp"

#include "architecture/AbstractSubsystem.hpp"
#include "subsystems/Lift.hpp"

void StartLiftingUp::execute() {
    AbstractSubsystem::get_instance<Lift>().set_manual_direction(1);
}
