#include "agent.h"
#include "action.h"
#include "state.h"
#include <stdio.h>

void executeAgent(RLModel *m, RLAgent *agent) {
    RLState currentState = agent->initialState;
    RLState goalState = agent->goalState; 
    
    int steps = 0;

    while (currentState.id != goalState.id && steps < agent->maxIter) {
        RLAction action = RLModelGetBestAction(m, currentState);        
        RLState nextState = RLModelGetNextState(m, currentState, action);

        printf("  Step %d : %s --[%s]--> %s\n", steps, currentState.label, action.name, nextState.label);
        
        currentState = nextState;
        steps++;
        if (currentState.id == 516 || currentState.id == 517) break;
    }

    RLAction action = RLModelGetBestAction(m, currentState);
    agent->reward = RLModelGetReward(m, currentState, action);
    agent->sucess = (currentState.id == goalState.id);
}
