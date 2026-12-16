#include "bn_core.h"
#include "bn_fixed.h"
#include "bn_keypad.h"
#include "bn_camera_ptr.h"
#include "bn_sprite_ptr.h"
#include "bn_regular_bg_ptr.h"

#include "bn_sprite_items_hero.h"
#include "bn_regular_bg_items_arena.h"

#include "map_data.h"

// Bo sprite hero: 64x64 moi frame, 25 frame xep thanh 1 cot dai.
// 5 huong, moi huong 5 frame:
//   huong: 0 = xuong (nhin truoc), 1 = xuong-phai, 2 = phai, 3 = len-phai, 4 = len (quay lung)
//   frame: 0 = dung yen, 1 = dung yen (tho), 2 = buoc chan trai, 3 = 2 chan bang nhau, 4 = buoc chan phai
// Huong trai = lat ngang cua huong phai.
// frame_index = huong * 5 + frame

namespace
{
    constexpr int MAP_HALF = 256;   // map 512x512 px, tam o (0, 0)
    constexpr int MAP_TILES = 64;   // 64x64 o, moi o 8px

    constexpr int FRAMES_PER_DIR = 5;
    constexpr int BREATH_TICKS = 30;   // doi frame tho moi 0.5 giay
    constexpr int STEP_TICKS = 6;      // doi frame di bo moi 0.1 giay

    constexpr int walk_sequence[4] = { 2, 3, 4, 3 };

    bool blocked_at(int x, int y)
    {
        int tx = (x + MAP_HALF) >> 3;
        int ty = (y + MAP_HALF) >> 3;

        if(tx < 0 || ty < 0 || tx >= MAP_TILES || ty >= MAP_TILES)
        {
            return true;
        }

        return map_blocked[ty * MAP_TILES + tx] != 0;
    }

    // Hitbox nho o chan hero (sprite 64x64, chan nam o khoang y + 28)
    bool hero_blocked(int x, int y)
    {
        return blocked_at(x - 6, y + 22) || blocked_at(x + 6, y + 22) ||
               blocked_at(x - 6, y + 28) || blocked_at(x + 6, y + 28);
    }
}

int main()
{
    bn::core::init();

    bn::camera_ptr camera = bn::camera_ptr::create(0, 0);

    bn::regular_bg_ptr arena = bn::regular_bg_items::arena.create_bg(0, 0);
    arena.set_camera(camera);

    // Spawn trong base xanh (goc duoi trai)
    bn::fixed x = -188;
    bn::fixed y = 190;

    bn::sprite_ptr hero = bn::sprite_items::hero.create_sprite(x, y);
    hero.set_camera(camera);

    bn::fixed speed = 1.5;
    bn::fixed diagonal = 0.7;   // di cheo khong bi nhanh hon

    int dir = 0;                // huong hien tai (0..4)
    bool flip = false;          // lat ngang cho huong trai
    int current_frame = 0;
    int breath_tick = 0;
    bool breath = false;
    int step_tick = 0;
    int step_index = 0;

    while(true)
    {
        bn::fixed dx = 0;
        bn::fixed dy = 0;

        if(bn::keypad::left_held())  { dx -= speed; }
        if(bn::keypad::right_held()) { dx += speed; }
        if(bn::keypad::up_held())    { dy -= speed; }
        if(bn::keypad::down_held())  { dy += speed; }

        bool moving = dx != 0 || dy != 0;

        if(dx != 0 && dy != 0)
        {
            dx = dx * diagonal;
            dy = dy * diagonal;
        }

        // Chon huong theo phim dang bam. Dung yen thi giu huong cu.
        if(moving)
        {
            if(dy < 0)
            {
                dir = (dx == 0) ? 4 : 3;
            }
            else if(dy > 0)
            {
                dir = (dx == 0) ? 0 : 1;
            }
            else
            {
                dir = 2;
            }

            flip = dx < 0;
        }

        // Di chuyen + va cham (tach rieng truc x va y de truot doc tuong)
        if(dx != 0)
        {
            bn::fixed nx = x + dx;

            if(! hero_blocked(nx.integer(), y.integer()))
            {
                x = nx;
            }
        }

        if(dy != 0)
        {
            bn::fixed ny = y + dy;

            if(! hero_blocked(x.integer(), ny.integer()))
            {
                y = ny;
            }
        }

        hero.set_position(x, y);
        hero.set_horizontal_flip(flip);

        // Chon frame: di bo quay vong 2,3,4,3 ; dung yen doi 0/1 de ra nhip tho
        int frame_in_dir;

        if(moving)
        {
            breath_tick = 0;
            breath = false;
            ++step_tick;

            if(step_tick >= STEP_TICKS)
            {
                step_tick = 0;
                step_index = (step_index + 1) & 3;
            }

            frame_in_dir = walk_sequence[step_index];
        }
        else
        {
            step_tick = 0;
            step_index = 0;
            ++breath_tick;

            if(breath_tick >= BREATH_TICKS)
            {
                breath_tick = 0;
                breath = ! breath;
            }

            frame_in_dir = breath ? 1 : 0;
        }

        int wanted_frame = dir * FRAMES_PER_DIR + frame_in_dir;

        if(wanted_frame != current_frame)
        {
            current_frame = wanted_frame;
            hero.set_tiles(bn::sprite_items::hero.tiles_item(), current_frame);
        }

        // Camera bam hero, khong cho lo ra ngoai map
        bn::fixed cx = x;
        bn::fixed cy = y;

        if(cx < -136) { cx = -136; }
        if(cx > 136)  { cx = 136; }
        if(cy < -176) { cy = -176; }
        if(cy > 176)  { cy = 176; }

        camera.set_position(cx, cy);

        bn::core::update();
    }
}
