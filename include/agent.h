#ifndef __RL_AGENT_H__
#define __RL_AGENT_H__

#include "model.h"
#include <stdbool.h>

typedef struct s_rl_agent {
    char *name;
    RLState initialState;
    RLState goalState;
    int maxIter;
    float reward;
    bool sucess;
} RLAgent;

void executeAgent(RLModel *m, RLAgent* a);

#endif
