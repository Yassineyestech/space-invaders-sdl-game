#ifndef ENTITY_H
#define ENTITY_H

typedef enum {
    STATE_MENU,
    STATE_PLAY,
    STATE_PAUSE,
    STATE_GAMEOVER,
    STATE_VICTORY,
} GameState;

typedef enum {
    ENEMY_RESISTANT,   // High health
    ENEMY_FAST,        // High  speed 
    ENEMY_STANDARD,      // Standard enemy       
} EnemyType;

typedef struct
{
    float x, y;
    float vx, vy;
    int w, h;
    bool alive;
    int health;
    EnemyType type;
} Entity;



#endif
