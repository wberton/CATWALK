// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#include <stdlib.h>
#include <string.h>

#include "Joystick.h"

Joystick* joystick_create () {
    Joystick *element = (Joystick*) malloc (sizeof(Joystick));

	if (!element) {
        return NULL;
    }

	memset(element, 0, sizeof(Joystick));

	return element;
}

void joystick_down (Joystick *element) {
    if (element) {
        element->down ^= 1;
    }
}

void joystick_left (Joystick *element) {
    if (element) {
        element->left ^= 1;
    }
}

void joystick_right (Joystick *element) {
    if (element) {
        element->right ^= 1;
    }
}

void joystick_up (Joystick *element) {
    if (element) {
        element->up ^= 1;
    }
}

void joystick_jump (Joystick *element) {
    if (element) {
        element->jump ^= 1;
    }
}

void joystick_select (Joystick *element) {
    if (element) {
        element->select ^= 1;
    }
}

void destroy_joystick (Joystick *element) {
    if (element) {
        free(element);
    }
}