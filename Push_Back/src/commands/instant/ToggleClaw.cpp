#include "ToggleClaw.hpp"

#include "architecture/AbstractSubsystem.hpp"
#include "subsystems/Claw.hpp"

void ToggleClaw::execute()
{
    auto& claw = AbstractSubsystem::get_instance<Claw>();
    claw.toggle();
}
