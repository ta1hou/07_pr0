#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fuji.h"

Device *device_create(const char *name, void (*on)(Device *), void (*off)(Device *)) {
    Device *d = malloc(sizeof(Device));
    d->name = name;
    d->state = 0;
    d->on = on;
    d->off = off;
    return d;
}

void device_on(Device *d) {
    d->state = 1;
    printf("%s включен\n", d->name);
}

void device_off(Device *d) {
    d->state = 0;
    printf("%s выключен\n", d->name);
}


Command *command_create(Device *device, int type) {
    Command *c = malloc(sizeof(Command));
    c->device = device;
    c->type = type;
    c->execute = command_execute;
    c->undo = command_undo;
    return c;
}

void command_execute(Command *cmd) {
    if (cmd->type == CMD_ON) cmd->device->on(cmd->device);
    else cmd->device->off(cmd->device);
}

void command_undo(Command *cmd) {
    if (cmd->type == CMD_ON) cmd->device->off(cmd->device);
    else cmd->device->on(cmd->device);
}

MacroCommand *macro_create() {
    MacroCommand *m = malloc(sizeof(MacroCommand));
    m->count = 0;
    return m;
}

void macro_add(MacroCommand *macro, Command *cmd) {
    if (macro->count < MAX_MACRO_CMDS)
        macro->commands[macro->count++] = cmd;
}

void macro_execute(MacroCommand *macro) {
    for (int i = 0; i < macro->count; i++)
        macro->commands[i]->execute(macro->commands[i]);
}

void macro_undo(MacroCommand *macro) {
    for (int i = macro->count - 1; i >= 0; i--)
        macro->commands[i]->undo(macro->commands[i]);
}

Remote *remote_create() {
    Remote *r = malloc(sizeof(Remote));
    memset(r, 0, sizeof(Remote));
    return r;
}

void remote_set(Remote *r, int slot, Command *on, Command *off) {
    if (slot < 0 || slot >= MAX_SLOTS) return;
    r->on[slot] = on;
    r->off[slot] = off;
}

static void push_undo(Remote *r, Command *cmd) {
    if (r->undo_top < MAX_HISTORY)
        r->undo_stack[r->undo_top++] = cmd;
}

static Command *pop_undo(Remote *r) {
    return r->undo_top > 0 ? r->undo_stack[--r->undo_top] : NULL;
}

static void push_redo(Remote *r, Command *cmd) {
    if (r->redo_top < MAX_HISTORY)
        r->redo_stack[r->redo_top++] = cmd;
}

static Command *pop_redo(Remote *r) {
    return r->redo_top > 0 ? r->redo_stack[--r->redo_top] : NULL;
}

void remote_on(Remote *r, int slot) {
    if (!r->on[slot]) { printf("Слот %d пуст\n", slot); return; }
    r->on[slot]->execute(r->on[slot]);
    push_undo(r, r->on[slot]);
    r->redo_top = 0;
}

void remote_off(Remote *r, int slot) {
    if (!r->off[slot]) { printf("Слот %d пуст\n", slot); return; }
    r->off[slot]->execute(r->off[slot]);
    push_undo(r, r->off[slot]);
    r->redo_top = 0;
}

void remote_undo(Remote *r) {
    Command *cmd = pop_undo(r);
    if (!cmd) { printf("Нечего отменять\n"); return; }
    cmd->undo(cmd);
    push_redo(r, cmd);
}

void remote_redo(Remote *r) {
    Command *cmd = pop_redo(r);
    if (!cmd) { printf("Нечего повторять\n"); return; }
    cmd->execute(cmd);
    push_undo(r, cmd);
}
