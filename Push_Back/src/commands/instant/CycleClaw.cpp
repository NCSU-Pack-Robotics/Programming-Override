#include "CycleClaw.hpp"

CycleClaw::CycleClaw() {}

void CycleClaw::execute() {
    // Steps the claw one postion forward.
    Claw::ClawPos cur_pos = claw.get_current_pos();
    uint8_t index = 0;
    for (int i = 0; i < Claw::ClawPosList.size(); i += 1){
        if (cur_pos == Claw::ClawPosList[i]){
            index = i;
            break;
        }
    }
    index = (index+1)%Claw::ClawPosList.size();
    claw.set_claw_pos(Claw::ClawPosList[index]);
}
