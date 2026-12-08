#include "StopLifting.hpp"

#include "Config.hpp"
#include "architecture/AbstractSubsystem.hpp"
#include "subsystems/Lift.hpp"

void StopLifting::execute()
{
    auto& lift = AbstractSubsystem::get_instance<Lift>();
    // lift.set_drive_power(0);
}
