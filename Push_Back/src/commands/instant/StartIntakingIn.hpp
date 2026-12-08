#pragma once
#include "architecture/commands/InstantCommand.hpp"

class StartIntakingIn : public InstantCommand {
public:
    StartIntakingIn();
protected:
    void execute() override;
};
