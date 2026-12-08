#pragma once

#include "architecture/commands/InstantCommand.hpp"

class StartIntakingOut : public InstantCommand {
public:
    StartIntakingOut();
protected:
    void execute() override;
};
