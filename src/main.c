// main.c
#include <SDL2/SDL.h>
#include <stdbool.h>
#include "entity.h"
#include "game.h"

#include <time.h>


int main(void)
{
    srand(time(NULL));
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    if (!init(&window, &renderer))
    {
        return 1;
    }

    bool running = true;
    Uint32 last_ticks = SDL_GetTicks();  // 'Store the current time'

    Entity player = {
        .x = SCREEN_WIDTH / 2 - PLAYER_WIDTH / 2,
        .y = SCREEN_HEIGHT - 60,
        .w = PLAYER_WIDTH,
        .h = PLAYER_HEIGHT,
        .vx = 0,
        .vy = 0,
        .alive=true,
        .health=3 ,
        };
    

    Entity bullet = {0};
    bool bullet_active = false;

    Entity bullet_enemy={0};
    bool bullet_enemy_active=false;

    Entity heart_bonus = {0};
    bool heart_active = false;
//'Construction Of the Invaders Grid'
    Entity invaders[INVADERS_ROWS * INVADERS_COLS]; 
    reset_game(&player, invaders, &bullet_active, &bullet_enemy_active);  
    GameState current_state = STATE_MENU;
    
    while (running)
    {
        Uint32 ticks = SDL_GetTicks();   //'Time'
        float dt = (ticks - last_ticks) / 1000.0f;
        if (dt > 0.05f)
            dt = 0.05f;
        last_ticks = ticks;

        SDL_PumpEvents();  //'Kind of refresh input informations'
        const Uint8 *keys = SDL_GetKeyboardState(NULL);
        handle_input(&running, keys, &player, &bullet, &bullet_active, &current_state, invaders, &bullet_enemy_active); 
        update(&player, &bullet, &bullet_enemy, invaders, &heart_bonus, &heart_active, &bullet_active, &bullet_enemy_active,dt, &current_state); 
        render(renderer, &player, &bullet, &bullet_enemy, invaders, &heart_bonus, heart_active, bullet_active, bullet_enemy_active, current_state);
    }

    cleanup(window, renderer);
    return 0;  
}
