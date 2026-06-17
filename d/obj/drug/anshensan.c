// anshensan.c 安神散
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
        set_name(HIB"安神散"NOR, ({"an shen san", "anshen", "san", "shen yao"}));
        if (clonep())
                set_default_object(__FILE__);
        else {
                set("unit", "些");
                set("base_unit", "包");
                set("long", "一包安神散，能大量恢复精神。\n");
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
        if ((int)this_player()->query("sen") >= (int)this_player()->query_maxsen())
                return notify_fail("你现在不需要用安神散。\n");
        this_player()->receive_heal("sen", 2000);
        message_vision("$N服下一包安神散，顿时神采奕奕。\n", this_player());
        if (query_amount() > 1)
                add_amount(-1);
        else
                destruct(this_object());
        return 1;
}
