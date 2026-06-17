#include <ansi.h>
inherit ITEM;

void create()
{
        set_name("试炼令", ({"shilian ling","ling","door"}) );
        set_weight(5);
        set("no_get",1);
        set("is_monitored",1);
        if( clonep() )
                set_default_object(__FILE__);
        else {
                set("long", GRN"凭此令可进入新手试炼副本锻炼一番。(enter door)\n"NOR);
                set("unit", "枚");
                set("lore",1);
                set("value", 0);
        }
        setup();
}

void init()
{
        add_action("do_enter","enter");
}

int do_enter(string arg)
{
	object me = this_player();

        if( !arg || arg!="door")
                return 0;

	if( time() < me->query("maze/xinshou")+1800 )
	{
		write(HIR"【新手试炼】你体力尚未恢复，还需等待"
		      +sprintf("%d",(1800-(time()-me->query("maze/xinshou")))/60+1)
		      +"分钟才能再次试炼。\n"NOR);
		return 1;
	}

	me->delete_temp("maze");
	if( MAZE_D->enter_maze(me, "xinshou") )
	{
        	me->set_temp("maze_xinshou",1);
        	me->set_temp("maze_dir","xinshou");
        	me->set("maze/xinshou",time());
		tell_object(me, HIY"【新手试炼】你进入了废弃砖窑，小心前行！\n"NOR);
	}
	else
	{
		write(HIR"副本创建失败，请稍后再试。\n"NOR);
	}
        destruct(this_object());
        return 1;
}
