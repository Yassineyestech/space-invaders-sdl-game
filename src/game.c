//fichier game.c
#include <SDL2/SDL.h>
#include "game.h"
#include <stdio.h>
#include "entity.h"

bool check_collision(Entity *a, Entity *b)
{    return (a->x < b->x + b->w &&
            a->x + a->w > b->x &&
            a->y < b->y + b->h &&
            a->y + a->h > b->y);
}

bool init(SDL_Window **window, SDL_Renderer **renderer)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        SDL_Log("Erreur SDL_Init: %s", SDL_GetError());
        return false;
    }

    *window = SDL_CreateWindow("Space Invaders (SDL)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    if (!*window)
    {
        SDL_Log("Erreur SDL_CreateWindow: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED);
    if (!*renderer)
    {
        SDL_Log("Erreur SDL_CreateRenderer: %s", SDL_GetError());
        SDL_DestroyWindow(*window);
        SDL_Quit();
        return false;
    }

    return true;
}

void handle_input(bool *running, const Uint8 *keys, Entity *player, Entity *bullet, bool *bullet_active, GameState *current_state, Entity *invaders, bool *bullet_enemy_active)
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
            *running = false;

        if (event.type == SDL_KEYDOWN) {
            if (*current_state == STATE_MENU && event.key.keysym.scancode == SDL_SCANCODE_RETURN) {
                *current_state = STATE_PLAY;
            }
            if (*current_state == STATE_PLAY && event.key.keysym.scancode == SDL_SCANCODE_P) {
                *current_state = STATE_PAUSE;
            }
            else if (*current_state == STATE_PAUSE && event.key.keysym.scancode == SDL_SCANCODE_P) {
                *current_state = STATE_PLAY;
            }
            if ((*current_state == STATE_GAMEOVER || *current_state== STATE_VICTORY) && event.key.keysym.scancode == SDL_SCANCODE_R) {
                reset_game(player, invaders, bullet_active, bullet_enemy_active);
                *current_state = STATE_PLAY;
            }
        }
    }
   
   
    if (*current_state == STATE_PLAY)
    {

    player->vx = 0.0f;
    if (keys[SDL_SCANCODE_LEFT])
        player->vx = -PLAYER_SPEED;
    if (keys[SDL_SCANCODE_RIGHT])
        player->vx = PLAYER_SPEED;

    if (keys[SDL_SCANCODE_SPACE] && !*bullet_active)
    {
        *bullet_active = true;
        bullet->x = player->x + player->w / 2 - BULLET_WIDTH / 2;
        bullet->y = player->y;
        bullet->w = BULLET_WIDTH;
        bullet->h = BULLET_HEIGHT;
        bullet->vy = -BULLET_SPEED;
    }
}
}
/// upadate modified 
void update(Entity *player, Entity *bullet, Entity *bullet_enemy, Entity *invaders, Entity *heart_bonus, bool *heart_active, bool *bullet_active, bool *bullet_enemy_active, float dt, GameState *current_state)
{   
    if (*current_state == STATE_PLAY) {    
    player->x += player->vx * dt;

    if (player->x < 0)
        player->x = 0;
    if (player->x + player->w > SCREEN_WIDTH)
        player->x = SCREEN_WIDTH - player->w;

    if (*bullet_active)
    {
        bullet->y += bullet->vy * dt;
        if (bullet->y + bullet->h < 0)
            *bullet_active = false;   
    }
    // The alive invaders go down
    bool any_alive=false;
    for (int i=0; i< INVADERS_ROWS*INVADERS_COLS;i++){
            if (invaders[i].alive)  //only alive invaders move on
            { 
                any_alive=true;
                invaders[i].vy+= 0.25* dt ;  // Velocity progressively increasing ; acceleration 0.25
                invaders[i].y += invaders[i].vy * dt ;
                if (invaders[i].y > SCREEN_HEIGHT)
                { 
                   // *running=false;
                    *current_state = STATE_GAMEOVER;
                }
                if (*bullet_active)
                {
                
                    // AABB Collision  BULLET / INVADER
                    if (check_collision(bullet, &invaders[i]))
                    {     
                        invaders[i].health--; // Decrease health of the invader
                        if (invaders[i].health <= 0) {      
                        invaders[i].alive = false; // Destroy invader
                        }
                        *bullet_active = false;    // Destroy bullet
                        
                        if (!*heart_active  && (rand() % 100) < 5) // 5% chance to drop a heart
                        {   
                            *heart_active = true;
                            heart_bonus->x = invaders[i].x;
                            heart_bonus->y = invaders[i].y;
                            heart_bonus->w = 20; // heart dimensions
                            heart_bonus->h = 20;
                            heart_bonus->vy = 100.0f; 
                            heart_bonus->y += heart_bonus->vy * dt;

                            
                        }
                    }
                
            }       
        }
    }
    // Making the invaders able to fire the Player
    
    if (*bullet_enemy_active)
    {
        bullet_enemy->y += (BULLET_SPEED/2) *dt ;
        if (bullet_enemy->y + bullet_enemy->h > SCREEN_HEIGHT) 
        {
            *bullet_enemy_active = false;
            
        }
                    // AABB Collision bullet_enemy / Player
        if (check_collision(bullet_enemy, player))
            {
                    player->health--;
                    *bullet_enemy_active= false;
                if (player->health <=0)
                {   
                    printf("GAME OVER!");
                    //*running=false;
                    *current_state = STATE_GAMEOVER;
                }       
            }
    }
    
    if ( !*bullet_enemy_active)  
    {
        
        int n_alive = 0;
        for (int i = 0; i < INVADERS_ROWS; i++) {
            for (int j = 0; j < INVADERS_COLS; j++) {
                if (invaders[i*INVADERS_ROWS+j].alive) {
                    n_alive++;
                }
            }
        }
        int k = rand() % n_alive;
        int n_visited = 0;
        for (int i = 0; i < INVADERS_ROWS; i++) {
            for (int j = 0; j < INVADERS_COLS; j++) {
                if (invaders[i*INVADERS_ROWS+j].alive) {
                    if (n_visited == k) {
                        *bullet_enemy_active = true;
                        bullet_enemy->x = invaders[i*INVADERS_ROWS+j].x + invaders[i*INVADERS_ROWS+j].w / 2 - BULLET_WIDTH / 2;
                        bullet_enemy->w = BULLET_WIDTH;
                        bullet_enemy->h = BULLET_HEIGHT;
                        bullet_enemy->vy = BULLET_SPEED;
                        bullet_enemy->y = invaders[i*INVADERS_ROWS+j].y ;
                        
                    }
                    n_visited++;
                }
            }
        }
        
    }    
    if (!any_alive){
        printf("VICTORY! YOU WON !");   
        // *running=false;
        *current_state = STATE_GAMEOVER;
    }

    // Update heart bonus position
    if (*heart_active)
    {
        heart_bonus->y += heart_bonus->vy * dt;
        if (heart_bonus->y > SCREEN_HEIGHT)
        
            *heart_active = false;      
    // if the player collects the heart
        else if (check_collision(heart_bonus, player))
        {   
            if (player->health < 5)  // Max health limit
            player->health++;
            *heart_active = false;
        }
    }
}
}





void render(SDL_Renderer *renderer, Entity *player, Entity *bullet, Entity *bullet_enemy, Entity *invaders,Entity *heart_bonus, bool heart_active, bool bullet_active, bool bullet_enemy_active, GameState current_state)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    if (current_state == STATE_MENU)
    {
        // DRAW MENU: A green rectangle as a "Start" button
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_Rect start_btn = { SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 - 25, 200, 50 };
        SDL_RenderFillRect(renderer, &start_btn);
    }
    else if (current_state == STATE_PLAY || current_state == STATE_PAUSE)
    {
    SDL_Rect player_rect = {
        (int)player->x, (int)player->y,
        player->w, player->h};
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderFillRect(renderer, &player_rect);

    if (bullet_active)
    {
        SDL_Rect bullet_rect = {
            (int)bullet->x, (int)bullet->y,
            bullet->w, bullet->h};
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &bullet_rect);
    }

    if (bullet_enemy_active)
    {
        SDL_Rect bullet_enemy_rect = {
            (int)bullet_enemy->x, (int)bullet_enemy->y,
            bullet_enemy->w, bullet_enemy->h};
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &bullet_enemy_rect);
    }

    for (int i=0; i< INVADERS_ROWS*INVADERS_COLS;i++){
            if (invaders[i].alive)
            {
                SDL_Rect invader_rect = {
                    (int)invaders[i].x, (int)invaders[i].y,
                    invaders[i].w, invaders[i].h};
                switch (invaders[i].type)
                {
        case ENEMY_RESISTANT:
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // Yellow
            break;
        case ENEMY_FAST:
            SDL_SetRenderDrawColor(renderer, 0, 255, 255, 255); // Blue
            break;
        case ENEMY_STANDARD:
            SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);    // Purple
            break;
                 }
                SDL_RenderFillRect(renderer, &invader_rect);
            }
        }

    // HEALTH PLAYER HUD MINIMAL
    for (int i = 0; i < player->health; i++)
    {
        SDL_Rect healthBar = {
            10 + i * 30,   // spacing
            10,            // top of screen
            20,
            20
        };

        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &healthBar);

    
    }    
    if (heart_active)
    {
        SDL_Rect hr = {(int)heart_bonus->x, (int)heart_bonus->y, heart_bonus->w, heart_bonus->h };
        SDL_SetRenderDrawColor(renderer, 255, 105, 180, 255); // Rose
        SDL_RenderFillRect(renderer, &hr);
    }

    if (current_state == STATE_PAUSE) {
            // Draw a white semi-transparent overlay
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 100);
            SDL_Rect overlay = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
            SDL_RenderFillRect(renderer, &overlay);
        }
}
    else if (current_state == STATE_GAMEOVER) {
        // DRAW GAME OVER: Red Screen
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderClear(renderer);
    }
    else if (current_state == STATE_VICTORY) {
        // DRAW VICTORY: Green Screen
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderClear(renderer);
    }

    SDL_RenderPresent(renderer);

}



void cleanup(SDL_Window *window, SDL_Renderer *renderer)
{
    if (renderer)
        SDL_DestroyRenderer(renderer);
    if (window)
        SDL_DestroyWindow(window);
    SDL_Quit();
}


// void reset_game(Entity *player, Entity *invaders, bool *bullet_active, bool *bullet_enemy_active) {
//     player->health = 3;
//     player->x = SCREEN_WIDTH / 2 - player->w / 2;
//     for (int i = 0; i < INVADERS_ROWS * INVADERS_COLS; i++) {
//         invaders[i].alive = true;
//         invaders[i].y = (float)(i / INVADERS_COLS) * (INVADER_HEIGHT + INVADER_SPACING) + 50;
//         if (invaders[i].type == ENEMY_RESISTANT) invaders[i].health = 2;
//         else invaders[i].health = 1;
//     }
//     *bullet_active = false;
//     *bullet_enemy_active = false; 
// }


void reset_game(Entity *player, Entity *invaders, bool *bullet_active, bool *bullet_enemy_active)
{
    player->health = 3;
    player->x = SCREEN_WIDTH / 2 - player->w / 2;
    player->y = SCREEN_HEIGHT - 60;
    player->alive = true;

    // Invaders grid setup
    for (int row = 0; row < INVADERS_ROWS; row++) {
        for (int col = 0; col < INVADERS_COLS; col++) {
            int index = row * INVADERS_COLS + col;
            
            invaders[index].x = (float)(INVADER_SPACING + INVADER_WIDTH) * col + 100.0;
            invaders[index].y = (float)(INVADER_SPACING + INVADER_HEIGHT) * row + 50.0;
            invaders[index].w = INVADER_WIDTH;
            invaders[index].h = INVADER_HEIGHT;
            invaders[index].vx = 0;
            invaders[index].alive = true;

            int classe = rand() % 3;
            invaders[index].type = classe;

            switch (invaders[index].type) {
                case ENEMY_RESISTANT:
                    invaders[index].health = 2;
                    invaders[index].vy = INVADER_SPEED;
                    break;
                case ENEMY_FAST:
                    invaders[index].health = 1;
                    invaders[index].vy = INVADER_SPEED * 1.5f;
                    break;
                case ENEMY_STANDARD:
                    invaders[index].health = 1;
                    invaders[index].vy = INVADER_SPEED;
                    break;
            }
        }
    }
    *bullet_active = false;
    *bullet_enemy_active = false;
}

