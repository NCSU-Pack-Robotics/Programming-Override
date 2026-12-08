#include "CycleClaw.hpp"

#include "subsystems/Claw.hpp"

void CycleClaw::execute() {
    Claw& claw = AbstractSubsystem::get_instance<Claw>();

    // Steps the claw one position forward.
    Claw::ClawPos cur_pos = claw.get_current_pos();
    claw.set_claw_pos(static_cast<Claw::ClawPos>((cur_pos + 1) % Claw::ClawPosList.size()));
}
