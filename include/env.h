#ifndef __RL_ENV_H__
#define __RL_ENV_H__

#include "state.h"
#include "action.h"

typedef struct s_rl_env RLEnv;

// Signatures pour l'environnement dynamique
typedef int (*RLStepFunc)(int state, int action, float *reward, void *envContext);
typedef void (*RLResetFunc)(void *envContect);

// Creation de l'environnement statique
RLEnv *RLEnvCreate(int nStates, int nActions,
                   RLState *states, RLAction *actions,
                   int (*Generate)(RLState *, RLAction*, float**, float**));

// Creation de l'environnement dynamique
RLEnv *RLEnvCreateDynamic(int nStates, int nActions,
                    RLState *states, RLAction *actions,
                    RLStepFunc stepfunc, RLResetFunc resetFunc,
                    void *envContext);

void RLEnvDelete(RLEnv **env);
void RLEnvReset(RLEnv *env);

RLAction RLEnvGetAction(RLEnv *e, int a);
RLState RLEnvGetState(RLEnv *e, int s);
int RLEnvGetNS(RLEnv *e);
int RLEnvGetNA(RLEnv *e);
float *RLEnvGetTransitionArray(RLEnv *e, int s, int a);
int RLEnvGetTransitionState(RLEnv *e, int s, int a);
float RLEnvGetR(RLEnv *e, int s, int a);

#endif
