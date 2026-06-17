#include <ansi.h>

inherit ITEM;

void create()
{
        set_name(HIY"新手锦囊"NOR,({"jinnang","jin nang","bag"}));
        set_weight(100);
        if( clonep() )
                set_default_object(__FILE__);
        else {
                set("unit", "个");
                set("long", "新手专用锦囊，1-9级每级可以打开一次，获得当前等级上限50%的经验、潜能、道行。\n用 open jinnang 打开。\n");
                set("material", "silk");
                set("no_sell", 1);
                set("no_drop", 1);
                set("no_give", 1);
                set("no_put", 1);
                set("no_steal", 1);
        }
}

void init()
{
        add_action("do_open", "open");
}

int do_open(string arg)
{
        object me = this_player();
        int level, pot_gain, exp_gain, dx_gain;
        int last_level;

        if (!id(arg))
                return notify_fail("你要打开什么？\n");

        level = me->query_level();
        if (level < 1 || level > 9)
                return notify_fail("你现在用不着这个了。\n");

        last_level = me->query("giftmark/jinnang_level");
        if (last_level >= level)
                return notify_fail("你已经在当前等级打开过新手锦囊了，升到下一级再来吧。\n");

        exp_gain = me->query_max_exp() / 2;
        pot_gain = level * 5000 / 2;
        dx_gain = level * 4500 / 2;

        me->add("combat_exp", exp_gain);
        me->add("potential", pot_gain);
        me->add("daoxing", dx_gain);
        me->set("giftmark/jinnang_level", level);
        me->save();

        tell_object(me, sprintf(HIY"\n你打开新手锦囊，获得了%d点武学经验、%d点潜能、%d点道行！\n\n"NOR, exp_gain, pot_gain, dx_gain));

        if (level >= 9)
        {
                tell_object(me, HIY"新手锦囊中的宝物已经全部取出，锦囊化为一道轻烟消失了。\n"NOR);
                destruct(this_object());
        }
        else
        {
                tell_object(me, HIY"你还有"+(9-level)+"次打开新手锦囊的机会。\n"NOR);
        }

        return 1;
}
