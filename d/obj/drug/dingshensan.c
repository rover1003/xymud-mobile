// dingshensan.c 定神散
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
        set_name(HIB"定神散"NOR, ({"ding shen san", "dingshen", "san", "shen yao"}));
        if (clonep())
                set_default_object(__FILE__);
        else {
                set("unit", "些");
                set("base_unit", "包");
                set("long", "一包定神散，能恢复不少精神。\n");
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
        if ((int)this_player()->query("sen") >= (int)this_player()->query_maxsen())
                return notify_fail("你现在不需要用定神散。\n");
        this_player()->receive_heal("sen", 500);
        message_vision("$N服下一包定神散，精神清爽了许多。\n", this_player());
        if (query_amount() > 1)
                add_amount(-1);
        else
                destruct(this_object());
        return 1;
}
