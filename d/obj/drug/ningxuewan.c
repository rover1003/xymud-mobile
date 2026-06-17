// ningxuewan.c 凝血丸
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
        set_name(HIR"凝血丸"NOR, ({"ning xue wan", "ningxue", "wan", "xue yao"}));
        if (clonep())
                set_default_object(__FILE__);
        else {
                set("unit", "些");
                set("base_unit", "粒");
                set("long", "一粒上好的凝血丸，能恢复不少气血。\n");
                set("value", 100);
                set("drug_type", "良药");
        }
        set_amount(1);
        setup();
}

int do_eat(string arg)
{
        if (!id(arg))
                return notify_fail("你要吃什么药？\n");
        if ((int)this_player()->query("kee") >= (int)this_player()->query_maxkee())
                return notify_fail("你现在不需要用凝血丸。\n");
        this_player()->receive_heal("kee", 500);
        message_vision("$N吃下一粒凝血丸，气色看起来好多了。\n", this_player());
        if (query_amount() > 1)
                add_amount(-1);
        else
                destruct(this_object());
        return 1;
}
