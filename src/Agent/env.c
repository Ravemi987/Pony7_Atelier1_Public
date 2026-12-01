#include "env.h"

#include <stdlib.h>

/* 
Environnement avec un tableau de transition (3D)
et un tableau de récompenses (1D).
Il contient aussi les fonctions d'accès à cet environnement.
Un environnement est une interface dont l'utilisateur n'a pour le moment qu'à
implanter la fonction de génération des tableaux de données. Plus tard, les fonctions
de transitions et de reward seront aussi dynamiques.
*/
struct s_rl_env {
    // Dimensions des données
    int nS;
    int nA;

    // Tableaux en entrée
    RLState *states;
    RLAction *actions;

    // Mode statique (matrices)
    float *transitions;
    float *rewards;
    int (*Generate)(RLState *, RLAction*, float**, float**);

    // Mode dynamique (boîte noire)
    RLStepFunc stepFunc;
    RLResetFunc resetFunc;
    void *envContext;
    float lastReward;
};


/* 
Génération des données de l'environnement.
Fonction implantée par l'utilisateur
 */
int RLEnvInit(RLEnv *env) {
    if (env->Generate == NULL) return 0;
    return env->Generate(
        env->states, env->actions,
        &(env->transitions), &(env->rewards)
    );
}

/*
Créé un environnement statique
*/
RLEnv *RLEnvCreate(int nStates, int nActions,
                   RLState *states, RLAction *actions,
                   int (*Generate)(RLState *, RLAction*, float**, float**)) {
    RLEnv *env = calloc(1, sizeof(struct s_rl_env));

    env->nS = nStates;
    env->nA = nActions;
    env->states = states;
    env->actions = actions;
    env->transitions = NULL;
    env->Generate = Generate;

    if (RLEnvInit(env) == -1) {
        free(env);
        return NULL;
    }

    return env;
}

/*
Créé un environnement dynamique
*/
RLEnv *RLEnvCreateDynamic(int nStates, int nActions,
                          RLState *states, RLAction *actions,
                          RLStepFunc stepFunc, RLResetFunc resetFunc,
                          void *envContext) {
    RLEnv *env = calloc(1, sizeof(struct s_rl_env));

    env->nS = nStates;
    env->nA = nActions;
    env->states = states;
    env->actions = actions;
    env->stepFunc = stepFunc;
    env->resetFunc = resetFunc;
    env->envContext = envContext;

    return env;
}

void RLEnvReset(RLEnv *e) {
    if (e != NULL && e->resetFunc != NULL) {
        e->resetFunc(e->envContext);
    }
}

/*
Libère un environnement
*/
void RLEnvDelete(RLEnv **env) {
    if ((*env) == NULL) return;
    free((*env)->transitions);
    free((*env)->rewards);
    free(*env);
    *env = NULL;
}

/* Getters */

int RLEnvGetNS(RLEnv *e) {
    return e->nS;
}

int RLEnvGetNA(RLEnv *e) {
    return e->nA;
}

RLAction RLEnvGetAction(RLEnv *e, int a) {
    return e->actions[a];
} 

RLState RLEnvGetState(RLEnv *e, int s) {
    return e->states[s];
}

/*
Prend en entrée un env avec une matrice 2D: la récompense pour chaque état et action
Retourne la récompense.
*/
float RLEnvGetR(RLEnv *e, int s, int a) {
    if (e->stepFunc != NULL) {
        return e->lastReward;
    }
    return e->rewards[s * e->nA + a];
}

/*
Prend en entrée un environnement.
Retourne un tableau 1D: les probabilités d'atteindre les nouveaux états.
*/
float *RLEnvGetTransitionArray(RLEnv *e, int s, int a) {
    if (e->transitions == NULL) return NULL;
    int offset = (s * e->nA * e->nS) + (a * e->nS);
    return &(e->transitions[offset]);
}

/*
Prend en entrée un environnement.
Retourne le nouvel état choisit (celui avec la plus haute probabilité).
*/
int RLEnvGetTransitionState(RLEnv *e, int s, int a) {
    if (e->stepFunc != NULL) {
        return e->stepFunc(s, a, &(e->lastReward), e->envContext);
    }

    int offset = (s * e->nA * e->nS) + (a * e->nS);
    float max = -1.0f;
    int newState = 0;

    for (int nextState = 0; nextState < e->nS; ++nextState) {
        float v = e->transitions[offset + nextState];
        if (v > 0.0f && v >= max) {
            max = v;
            newState = nextState;
        }
    }

    return newState;
}
