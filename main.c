#include <stdio.h>
#include <locale.h>
#include "fuji.h"

void light_on(Device *d) { device_on(d); }
void light_off(Device *d) { device_off(d); }
void tv_on(Device *d) { device_on(d); }
void tv_off(Device *d) { device_off(d); }
void ac_on(Device *d) { device_on(d); }
void ac_off(Device *d) { device_off(d); }

int main() {

    setlocale(LC_ALL, "ru-RU.UTF-8"); // если отработает не коректо то надо перед запуском выполнить chcp 65001


    Device *light = device_create("Свет", light_on, light_off);
    Device *tv = device_create("Телевизор", tv_on, tv_off);
    Device *ac = device_create("Кондиционер", ac_on, ac_off);

    Command *light_on_cmd = command_create(light, CMD_ON);
    Command *light_off_cmd = command_create(light, CMD_OFF);
    Command *tv_on_cmd = command_create(tv, CMD_ON);
    Command *tv_off_cmd = command_create(tv, CMD_OFF);
    Command *ac_on_cmd = command_create(ac, CMD_ON);
    Command *ac_off_cmd = command_create(ac, CMD_OFF);

    Remote *remote = remote_create();
    remote_set(remote, 0, light_on_cmd, light_off_cmd);
    remote_set(remote, 1, tv_on_cmd, tv_off_cmd);
    remote_set(remote, 2, ac_on_cmd, ac_off_cmd);

    printf("\n Обычные команды \n");
    remote_on(remote, 0);
    remote_on(remote, 1);
    remote_off(remote, 0);
    remote_undo(remote);
    remote_redo(remote);

    printf("\n Макрокоманда \n");
    MacroCommand *macro = macro_create();
    macro_add(macro, light_on_cmd);
    macro_add(macro, tv_on_cmd);
    macro_add(macro, ac_on_cmd);

    printf("Выполняем макро:\n");
    macro_execute(macro);

    printf("Отмена макро:\n");
    macro_undo(macro);

    printf("\n Проверка пустого слота \n");
    remote_on(remote, 4);

    return 0;
}
