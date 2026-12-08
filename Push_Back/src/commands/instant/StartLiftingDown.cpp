#include "StartLiftingDown.hpp"

#include "architecture/AbstractSubsystem.hpp"
#include "subsystems/Lift.hpp"

void StartLiftingDown::execute() {
    AbstractSubsystem::get_instance<Lift>().set_manual_direction(-1);
}
