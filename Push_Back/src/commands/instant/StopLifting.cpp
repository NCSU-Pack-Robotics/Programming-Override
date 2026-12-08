#include "StopLifting.hpp"

#include "architecture/AbstractSubsystem.hpp"
#include "subsystems/Lift.hpp"

void StopLifting::execute() {
    AbstractSubsystem::get_instance<Lift>().set_manual_direction(0);
}
