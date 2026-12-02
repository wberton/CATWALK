// WILSON BERTONCELLO JUNIOR
// GRR 20240430

#ifndef __JOYSTICK__
#define __JOYSTICK__

// Estrutura do controle do player
typedef struct {
	unsigned char right; 
	unsigned char left;
	unsigned char up;
	unsigned char down;
    unsigned char jump;
    unsigned char select;
} Joystick;

// Funções do controle do player
Joystick* joystick_create ();
void joystick_down (Joystick *element);
void joystick_left (Joystick *element);
void joystick_right (Joystick *element);
void joystick_up (Joystick *element);
void joystick_jump (Joystick *element);
void joystick_select (Joystick *element);
void destroy_joystick (Joystick *element);


#endif