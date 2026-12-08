#pragma once

#include "architecture/AbstractSubsystem.hpp"
#include "architecture/commands/Command.hpp"
#include "subsystems/Lift.hpp"

class SetLiftPosition : public Command
{
    Lift& lift = AbstractSubsystem::get_instance<Lift>();
    int32_t target_lift_pos;
    int32_t completion_lift_pos;
protected:
    void initialize() override;
    void periodic() override;
    bool is_complete() override;
    void shutdown() override;
public:
    /** Sets the lift to a specified position.
     * @param lift_percent A value [0-1] that specifies the percent of the lift where 0 is fully down and 1 is fully up.
     * @param completion_percent A value [0-1] that specifies the margin of error before the command completes. If the lifts position comes within completion_percent percent of the target it will end.
     */
    SetLiftPosition(double lift_percent, double completion_percent = 0.5) :
        target_lift_pos(lift_percent * Lift::LIFT_TOP),
        completion_lift_pos(target_lift_pos * completion_percent)
    {};
};
