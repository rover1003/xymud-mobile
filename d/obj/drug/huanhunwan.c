// huanhunwan.c 还魂丸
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
        set_name(HIR"还魂丸"NOR, ({"huan hun wan", "huanhun", "wan", "xue yao"}));
        if (clonep())
                set_default_object(__FILE__);
        else {
                set("unit", "些");
                set("base_unit", "粒");
                set("long", "一粒珍贵的还魂丸，能大量恢复气血。\n");
                set("value", 1000);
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
                return notify_fail("你现在不需要用还魂丸。\n");
        this_player()->receive_heal("kee", 2000);
        message_vision("$N吃下一粒还魂丸，脸色瞬间红润起来。\n", this_player());
        if (query_amount() > 1)
                add_amount(-1);
        else
                destruct(this_object());
        return 1;
}
