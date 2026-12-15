#include "bn_core.h"
#include "bn_color.h"
#include "bn_keypad.h"
#include "bn_bg_palettes.h"
#include "bn_sprite_ptr.h"

#include "bn_sprite_items_hero.h"

int main()
{
    bn::core::init();

    // Nen xanh la (mau 5-bit: 0..31)
    bn::bg_palettes::set_transparent_color(bn::color(6, 18, 8));

    bn::sprite_ptr hero = bn::sprite_items::hero.create_sprite(0, 0);

    while(true)
    {
        if(bn::keypad::left_held())
        {
            hero.set_x(hero.x() - 1);
            hero.set_horizontal_flip(true);
        }

        if(bn::keypad::right_held())
        {
            hero.set_x(hero.x() + 1);
            hero.set_horizontal_flip(false);
        }

        if(bn::keypad::up_held())
        {
            hero.set_y(hero.y() - 1);
        }

        if(bn::keypad::down_held())
        {
            hero.set_y(hero.y() + 1);
        }

        bn::core::update();
    }
}
