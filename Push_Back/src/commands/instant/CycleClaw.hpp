#pragma once

#include "architecture/commands/InstantCommand.hpp"
#include "subsystems/Claw.hpp"

/**
 * This command sets the pose of the robot to a specified location.
 * This command should be used for resetting the robot's position when we know the position for sure.
 * For example, after the robot hits a wall to align itself.
 */
class CycleClaw : public InstantCommand {
    /** An instance of the Drivetrain class to set the pose of */
    Claw& claw = AbstractSubsystem::get_instance<Claw>();

public:
    /**
     * Constructor for CycleClaw Command.
     */
    explicit CycleClaw();

    void execute() override;
};