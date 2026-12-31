// AmigaOS 4 extras (amiga_os4.h): the ARexx port and Ctrl-C.
#include "amiga_os4.h"

#ifdef __amigaos4__
#include <proto/exec.h>
#include <proto/dos.h>
#include <proto/rexxsyslib.h>
#include <proto/wb.h>
#include <rexx/storage.h>
#include <dos/dos.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct MsgPort *port;
static char port_name[40];

void amiga_port_open(const char *product)
{
    char base[32];
    size_t n = 0;
    for (const char *p = product; *p && n < sizeof base - 1; p++)
        if (isalnum((unsigned char)*p)) base[n++] = toupper((unsigned char)*p);
    base[n] = 0;
    // another copy may be running: the next free name
    for (int i = 0; i < 10 && !port; i++) {
        if (i) snprintf(port_name, sizeof port_name, "%s.%d", base, i);
        else snprintf(port_name, sizeof port_name, "%s", base);
        IExec->Forbid();
        bool taken = IExec->FindPort(port_name) != NULL;
        IExec->Permit();
        if (!taken)
            port = IExec->AllocSysObjectTags(ASOT_PORT, ASOPORT_Name, port_name, ASOPORT_Public, TRUE, TAG_DONE);
    }
    if (port) {
        fprintf(stderr, "ARexx port: %s\n", port_name);
        atexit(amiga_port_close);          // never leave a public port behind
    } else port_name[0] = 0;
}

void amiga_port_close(void)
{
    if (!port) return;
    // nothing can arrive while forbidden: turn away what is waiting, then
    // free it (which takes it off the public list)
    IExec->Forbid();
    struct Message *m;
    while ((m = IExec->GetMsg(port))) {
        ((struct RexxMsg *)m)->rm_Result1 = 20;          // RC_FATAL
        ((struct RexxMsg *)m)->rm_Result2 = 0;
        IExec->ReplyMsg(m);
    }
    IExec->FreeSysObject(ASOT_PORT, port);
    IExec->Permit();
    port = NULL;
    port_name[0] = 0;
}

const char *amiga_port_name(void) { return port_name; }

bool amiga_poll(amiga_command_fn fn)
{
    if (IExec->SetSignal(0, SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C) return false;
    if (!port) return true;
    struct RexxMsg *m;
    while ((m = (struct RexxMsg *)IExec->GetMsg(port))) {
        if (!IRexxSys->IsRexxMsg(m) || (m->rm_Action & RXCODEMASK) != RXCOMM) {
            IExec->ReplyMsg((struct Message *)m);
            continue;
        }
        char line[256], *cmd = line, *arg;
        snprintf(line, sizeof line, "%s", m->rm_Args[0] ? (const char *)m->rm_Args[0] : "");
        while (*cmd == ' ' || *cmd == '\t') cmd++;
        for (arg = cmd; *arg && *arg != ' ' && *arg != '\t'; arg++) *arg = toupper((unsigned char)*arg);
        if (*arg) *arg++ = 0;
        while (*arg == ' ' || *arg == '\t') arg++;
        int rc = 0;
        const char *result = fn(cmd, arg, &rc);
        m->rm_Result1 = rc;
        m->rm_Result2 = 0;
        if (rc == 0 && result && (m->rm_Action & RXFF_RESULT))
            m->rm_Result2 = (int32)IRexxSys->CreateArgstring(result, strlen(result));
        IExec->ReplyMsg((struct Message *)m);
    }
    return true;
}

bool amiga_break(void) { return (IExec->SetSignal(0, SIGBREAKF_CTRL_C) & SIGBREAKF_CTRL_C) != 0; }

void amiga_delay(int ms) { IDOS->Delay((uint32)(ms + 19) / 20); }

const char *amiga_full_path(const char *path, char *buf, size_t n)
{
    char dir[1024];
    const char *name = "";
    BPTR lock = IDOS->Lock(path, SHARED_LOCK);
    if (!lock) {                            // not there yet: its drawer's path, and the name
        name = IDOS->FilePart(path);
        size_t len = (size_t)(name - path);
        if (len >= sizeof dir) return path;
        memcpy(dir, path, len);
        dir[len] = 0;
        if (!(lock = IDOS->Lock(dir, SHARED_LOCK))) return path;
    }
    bool ok = IDOS->NameFromLock(lock, buf, (int32)n) && (!*name || IDOS->AddPart(buf, name, (uint32)n));
    IDOS->UnLock(lock);
    return ok ? buf : path;
}

bool amiga_open_drawer(const char *path)
{
    return IWorkbench->OpenWorkbenchObject(path, TAG_DONE) != FALSE;
}
#else
typedef int amiga_os4_unused;           // ISO C wants something in every file
#endif
