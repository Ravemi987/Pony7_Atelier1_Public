#ifndef __AGENT_IMPL_TROIS_H__
#define __AGENT_IMPL_TROIS_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "action.h"
#include "state.h"

typedef void (*ActionFunc)(void *context);

typedef struct s_exploit_context {
    const char *binaryPath;
    uint64_t bufferAddr;
    uint8_t payload[512];
    size_t len;
    bool shellcodePlaced;
    bool retPlaced;
    bool verbose;
} ExploitContext;

/* Initialisation et récupération automatique de l'adresse du buffer */
int initExploitContext(ExploitContext *ctx, const char *binaryPath);
void savePayloadToFile(ExploitContext *ctx, const char *filename);

/* Actions métier (manipulent le payload en mémoire) */
void addNopSled4(void *args);
void addNopSled8(void *args);
void putShellcodeBefore(void *args);
void putRetAddr(void *args);
void putShellcodeAfter(void *args);

/* Callbacks pour l'environnement dynamique RLEnv */
int exploitStep(int state, int action, float *reward, void *envContext);
int runTargetBinary(ExploitContext *ctx);
void exploitReset(void *envContext);

#endif
