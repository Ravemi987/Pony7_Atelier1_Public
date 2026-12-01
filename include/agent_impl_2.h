#ifndef __AGEN_IMPL_DEUX__H__
#define __AGEN_IMPL_DEUX__H__

#include "action.h"
#include "state.h"
#include "utils.h"

/* Typedef */

typedef void (*ActionFunc)(void *context);


void scanSimu(void *args);

void exploitSimu(void *args);

void escalationSimu(void *args);

void exfiltrationSimu(void *args);

int generateCyberSimpleMatrices(RLState *sArray, RLAction*aArray,
                                   float **T, float **R);

#endif
