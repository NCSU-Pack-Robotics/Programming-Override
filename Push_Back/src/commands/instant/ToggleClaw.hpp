#pragma once


#include "architecture/commands/InstantCommand.hpp"

class ToggleClaw : public InstantCommand
{
public:
    void execute() override;
};
