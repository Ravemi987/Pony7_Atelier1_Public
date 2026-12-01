# ==========================================
# Makefile pour Sous-Répertoires
# ==========================================

CC = gcc
CFLAGS = -Wall -Wextra -g -O2 -Iinclude
LIBS = -lm

# Dossiers
SRCDIR = src
APPDIR = apps
INCDIR = include
OBJDIR = obj

# Trouve tous les .c dans src/ et ses sous-dossiers
UTILS_SRCS = $(shell find $(SRCDIR) -name "*.c")

# Transforme src/crypto/utils.c -> obj/utils.o
# On utilise 'notdir' pour ne pas recréer l'arborescence dans obj/
UTILS_OBJS = $(patsubst %.c, $(OBJDIR)/%.o, $(notdir $(UTILS_SRCS)))

# Indique à Make où chercher les fichiers sources (.c)
VPATH = $(shell find $(SRCDIR) -type d)

# Détection des programmes
APP_SRCS = $(wildcard $(APPDIR)/*.c)
TARGETS = $(patsubst $(APPDIR)/%.c, %, $(APP_SRCS))

# Cible vulnérable pour l'atelier
VULN_TARGET = vuln
VULN_SRC = vuln.c

all: $(OBJDIR) $(TARGETS) $(VULN_TARGET)

$(OBJDIR):
	mkdir -p $(OBJDIR)

# Compilation de la cible vulnérable (sans protections mémoire)
$(VULN_TARGET): $(VULN_SRC)
	$(CC) -m32 -fno-stack-protector -z execstack -no-pie -O0 $< -o $@
	@echo "--- Cible vulnérable $@ créée ---"

# Compilation des modules (grâce à VPATH, il trouve les .c)
$(OBJDIR)/%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Liaison finale
%: $(APPDIR)/%.c $(UTILS_OBJS)
	$(CC) $(CFLAGS) $< $(UTILS_OBJS) -o $@ $(LIBS)
	@echo "--- Exécutable $@ créé ---"

clean:
	rm -rf $(OBJDIR) $(TARGETS) $(VULN_TARGET) exploit.bin

.PHONY: all clean
