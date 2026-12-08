#pragma once
#include "architecture/commands/InstantCommand.hpp"

class LiftAccelerate : public InstantCommand
{
public:
    void execute() override;
};
