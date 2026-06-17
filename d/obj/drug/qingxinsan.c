// qingxinsan.c 清心散
#include <ansi.h>
inherit COMBINED_ITEM;

void setup()
{}

void init()
{
        add_action("do_eat", "eat");
}

void create()
{
        set_name(HIB"清心散"NOR, ({"qing xin san", "qingxin", "san", "shen yao"}));
        if (clonep())
                set_default_object(__FILE__);
        else {
                set("unit", "些");
                set("base_unit", "包");
                set("long", "一包清心散，能恢复少量精神。\n");
                set("value", 10);
                set("drug_type", "良药");
        }
        set_amount(1);
        setup();
}

int do_eat(string arg)
{
        if (!id(arg))
                return notify_fail("你要吃什么药？\n");
        if ((int)this_player()->query("sen") >= (int)this_player()->query_maxsen())
                return notify_fail("你现在不需要用清心散。\n");
        this_player()->receive_heal("sen", 100);
        message_vision("$N服下一包清心散，精神为之一振。\n", this_player());
        if (query_amount() > 1)
                add_amount(-1);
        else
                destruct(this_object());
        return 1;
}
