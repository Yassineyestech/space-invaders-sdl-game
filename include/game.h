#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>
#include <stdbool.h>
#include "entity.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define PLAYER_LIFES 3
#define PLAYER_WIDTH 50
#define PLAYER_HEIGHT 20
#define PLAYER_SPEED 400.0f

#define BULLET_WIDTH 10
#define BULLET_HEIGHT 20
#define BULLET_SPEED 600.0f

#define INVADERS_ROWS 5
#define INVADERS_COLS 12
#define INVADER_WIDTH 35
#define INVADER_HEIGHT 20
#define INVADER_SPACING 15
#define INVADER_SPEED 7.0f


bool init(SDL_Window **window, SDL_Renderer **renderer);
void handle_input(bool *running, const Uint8 *keys, Entity *player, Entity *bullet, bool *bullet_active, GameState *current_state, Entity *invaders, bool *bullet_enemy_active);
void update(Entity *player, Entity *bullet,Entity *bullet_enemy, Entity *invaders,Entity *heart_bonus, bool *heart_active, bool *bullet_active,bool *bullet_enemy_active,float dt, GameState *current_state);
void render(SDL_Renderer *renderer, Entity *player, Entity *bullet, Entity *bullet_enemy, Entity *invaders,Entity *heart_bonus, bool heart_active, bool bullet_active, bool bullet_enemy_active, GameState current_state);
void cleanup(SDL_Window *window, SDL_Renderer *renderer);
void reset_game(Entity *player, Entity *invaders, bool *bullet_active, bool *bullet_enemy_active);
bool check_collision(Entity *a, Entity *b);

#endif
