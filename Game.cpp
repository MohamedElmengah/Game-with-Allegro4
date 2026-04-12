#include <allegro.h>

#define BLOCKS_X 5
#define BLOCKS_Y 4

#define CELL 10
#define GRID 5

BITMAP *buffer;

SAMPLE *hit_sound;
SAMPLE *multi_hit_sound;

int paddle_x;
int ball_x, ball_y;
int ball_dx, ball_dy;

int blocks[BLOCKS_Y][BLOCKS_X][GRID][GRID];

int score;
int game_over;

int combo_hits = 0;
int combo_timer = 0;

int line_y = 300;

int gaps[4][2] = {
    {80, 140},
    {200, 260},
    {340, 400},
    {480, 540}
};

void reset_game() {
    paddle_x = 320;
    ball_x = 320;
    ball_y = 400;
    ball_dx = 3;
    ball_dy = -3;

    score = 0;
    game_over = 0;
    combo_hits = 0;
    combo_timer = 0;

    for(int y=0;y<BLOCKS_Y;y++)
        for(int x=0;x<BLOCKS_X;x++)
            for(int i=0;i<GRID;i++)
                for(int j=0;j<GRID;j++)
                    blocks[y][x][i][j] = 1;
}

void draw_line() {
    for(int x=0;x<640;x+=10){
        int draw = 1;
        for(int g=0;g<4;g++){
            if(x > gaps[g][0] && x < gaps[g][1])
                draw = 0;
        }
        if(draw)
            rectfill(buffer, x, line_y, x+6, line_y+4, makecol(180,180,180));
    }
}

void draw_blocks() {
    for(int y=0;y<BLOCKS_Y;y++){
        for(int x=0;x<BLOCKS_X;x++){

            int base_x = x*100 + 70;
            int base_y = y*60 + 50;

            int color = (x+y)%2 ? makecol(0,255,0) : makecol(255,150,0);

            for(int i=0;i<GRID;i++){
                for(int j=0;j<GRID;j++){
                    if(blocks[y][x][i][j]){
                        int bx = base_x + i*(CELL+2);
                        int by = base_y + j*(CELL+2);
                        rectfill(buffer, bx, by, bx+CELL, by+CELL, color);
                    }
                }
            }
        }
    }
}

void draw_paddle() {
    rectfill(buffer, paddle_x-50, 450, paddle_x+50, 470, makecol(0,255,255));
}

void draw_ball() {
    circlefill(buffer, ball_x, ball_y, 4, makecol(255,255,255));
}

void update_ball() {
    ball_x += ball_dx;
    ball_y += ball_dy;

    if(ball_x < 0 || ball_x > 640) ball_dx *= -1;
    if(ball_y < 0) ball_dy *= -1;

    if(ball_y > 440 && ball_x > paddle_x-50 && ball_x < paddle_x+50){
        ball_dy = -ball_dy;
        stop_sample(hit_sound);
        stop_sample(multi_hit_sound);
        play_sample(hit_sound,255,128,1000,0);
    }

    if(ball_y > 480) game_over = 1;

    if(ball_y > line_y-5 && ball_y < line_y+5){
        int blocked = 1;
        for(int g=0;g<4;g++){
            if(ball_x > gaps[g][0] && ball_x < gaps[g][1])
                blocked = 0;
        }
        if(blocked)
            ball_dy *= -1;
    }

    int hits = 0;

    for(int y=0;y<BLOCKS_Y;y++){
        for(int x=0;x<BLOCKS_X;x++){

            int base_x = x*100 + 70;
            int base_y = y*60 + 50;

            for(int i=0;i<GRID;i++){
                for(int j=0;j<GRID;j++){

                    if(blocks[y][x][i][j]){

                        int bx = base_x + i*(CELL+2);
                        int by = base_y + j*(CELL+2);

                        if(ball_x > bx && ball_x < bx+CELL &&
                           ball_y > by && ball_y < by+CELL){

                            blocks[y][x][i][j] = 0;
                            score++;
                            hits++;
                        }
                    }
                }
            }
        }
    }

    if(hits > 0){
        ball_dy *= -1;

        combo_hits += hits;
        combo_timer = 10;

        stop_sample(hit_sound);
        stop_sample(multi_hit_sound);

        if(combo_hits == 1){
            play_sample(hit_sound,255,128,1000,0);
        } else {
            play_sample(multi_hit_sound,255,128,1000,0);
        }
    }

    if(combo_timer > 0){
        combo_timer--;
    } else {
        combo_hits = 0;
    }
}

int main() {
    allegro_init();
    install_keyboard();
    install_sound(DIGI_AUTODETECT, MIDI_NONE, NULL);

    set_color_depth(16);
    set_gfx_mode(GFX_AUTODETECT_WINDOWED,640,480,0,0);

    buffer = create_bitmap(640,480);

    hit_sound = load_sample("hit.wav");
    multi_hit_sound = load_sample("multi.wav");

    reset_game();

    while(!key[KEY_ESC]){

        clear_to_color(buffer, makecol(20,20,80));

        if(!game_over){

            if(key[KEY_LEFT]) paddle_x -= 12;
            if(key[KEY_RIGHT]) paddle_x += 12;

            update_ball();

            draw_blocks();
            draw_line();
            draw_paddle();
            draw_ball();

            textprintf_ex(buffer, font, 10, 10, makecol(255,255,255), -1, "Score: %d", score);

        } else {
            textprintf_centre_ex(buffer, font, 320,240, makecol(255,0,0), -1, "GAME OVER");
            textprintf_centre_ex(buffer, font, 320,270, makecol(255,255,255), -1, "Press ENTER to restart");

            if(key[KEY_ENTER]){
                reset_game();
                rest(200);
            }
        }

        blit(buffer, screen,0,0,0,0,640,480);
        rest(20);
    }

    return 0;
}
END_OF_MAIN();