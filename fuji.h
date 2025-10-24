#ifndef FUJI_H
#define FUJI_H

#define MAX_SLOTS 5
#define MAX_HISTORY 20
#define MAX_MACRO_CMDS 10

enum CommandType {
    CMD_ON,
    CMD_OFF
};

typedef struct Device Device;
typedef struct Command Command;
typedef struct MacroCommand MacroCommand;
typedef struct Remote Remote;

struct Device {
    const char *name;
    int state;
    void (*on)(Device *);
    void (*off)(Device *);
};

struct Command {
    void (*execute)(Command *);
    void (*undo)(Command *);
    Device *device;
    int type;
};

struct MacroCommand {
    Command *commands[MAX_MACRO_CMDS];
    int count;
};

struct Remote {
    Command *on[MAX_SLOTS];
    Command *off[MAX_SLOTS];
    Command *undo_stack[MAX_HISTORY];
    Command *redo_stack[MAX_HISTORY];
    int undo_top;
    int redo_top;
};

Device *device_create(const char *name, void (*on)(Device *), void (*off)(Device *));
void device_on(Device *d);
void device_off(Device *d);

Command *command_create(Device *device, int type);
void command_execute(Command *cmd);
void command_undo(Command *cmd);

MacroCommand *macro_create();
void macro_add(MacroCommand *macro, Command *cmd);
void macro_execute(MacroCommand *macro);
void macro_undo(MacroCommand *macro);

Remote *remote_create();
void remote_set(Remote *r, int slot, Command *on, Command *off);
void remote_on(Remote *r, int slot);
void remote_off(Remote *r, int slot);
void remote_undo(Remote *r);
void remote_redo(Remote *r);

#endif
