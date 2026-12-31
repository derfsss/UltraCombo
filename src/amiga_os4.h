// AmigaOS 4 extras: an ARexx port, and Ctrl-C (a Shell's Break) to quit.
// On other systems these do nothing.
#ifndef AMIGA_OS4_H
#define AMIGA_OS4_H
#include <stdbool.h>
#include <stddef.h>

// Runs one ARexx command: the command's first word and the rest (may be "").
// Sets *rc (0 = done, 5 = warning, 10 = error) and returns the result string
// for scripts that ask for one (OPTIONS RESULTS), or NULL.
typedef const char *(*amiga_command_fn)(const char *cmd, const char *arg, int *rc);

#ifdef __amigaos4__
// Opens a public port named after `product` in capitals without spaces
// ("UltraCombo 2" -> ULTRACOMBO2; ULTRACOMBO2.1 ... when that is taken)
void amiga_port_open(const char *product);
void amiga_port_close(void);
const char *amiga_port_name(void);      // "" when there is none
// Answers waiting ARexx messages; false when Ctrl-C was pressed
bool amiga_poll(amiga_command_fn fn);
// True when Ctrl-C was pressed (the windows before a game: picker.c)
bool amiga_break(void);
void amiga_delay(int ms);                // in steps of 20 ms
// The path from the volume on ("PROGDIR:run" -> "Work:UltraCombo/run"), in buf; `path` itself when
// that fails. The last part needn't exist.
const char *amiga_full_path(const char *path, char *buf, size_t n);
// Opens a drawer's window on Workbench
bool amiga_open_drawer(const char *path);
#else
static inline void amiga_port_open(const char *product) { (void)product; }
static inline void amiga_port_close(void) {}
static inline const char *amiga_port_name(void) { return ""; }
static inline bool amiga_poll(amiga_command_fn fn) { (void)fn; return true; }
static inline bool amiga_break(void) { return false; }
#endif

#endif
