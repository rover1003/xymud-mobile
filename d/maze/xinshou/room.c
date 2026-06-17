#include <ansi.h>
inherit ROOM;
    
void create()
{
	set("short","废弃砖窑");
	set("long",@LONG
这里是城南一座废弃已久的砖窑。窑内到处是破碎的砖瓦和厚厚的
灰尘，空气中弥漫着一股霉味。角落里散落着一些动物的白骨，看
来这里已经成了野兽精怪的巢穴。四周静得可怕，只有偶尔从深处
传来几声低沉的嘶吼。
LONG);
        set("channel_id","新手试炼");
        set("alternative_die",1);
        setup();
}

void alternative_die(object who)
{
	int i,lost;
        object target;
        if( !who )
                return;
        if( userp(who) && !who->query_temp("maze_xinshou") )
        {
                set("alternative_die",0);
                who->die();
                set("alternative_die",1);
                return;
        }
        if( !userp(who) )
        {
        	if( !who->is_beast() )
        	{
        		message_vision ("\n$N惨叫一声，化作一道青烟散去。\n\n",who);
        		destruct(who);
        		return;
        	}
                who->dies();
                return;
        }
        
        //玩家死亡
        who->add_temp("maze/xinshou_died",1);
        i = who->query_temp("maze/xinshou_died");
        lost = 50 * i;
        if( lost>1000 ) lost = 1000;
        if( lost>who->query("combat_exp")/200 )
        	lost = who->query("combat_exp")/200;
        if( lost>0 )
        {	
		who->add("combat_exp",-lost);
		tell_object(who,HIR"【新手试炼】你损失了"+lost+"点武学经验。\n"NOR);
	}
        who->powerup(0,1);
        who->save(1);
        if( who->query_temp("maze/entry_room") )
        {
        	who->move(who->query_temp("maze/entry_room"),2);
		message_vision("\n$N浑身是伤，跌跌撞撞跑了回来。。。。\n",who);
		who->start_busy(3);
	}
	else
	{
		tell_object(who,HIG"【新手试炼】副本地图已销毁，你退出了试炼。\n"NOR);
		who->delete_temp("maze");
		who->move("/d/city/wuguan");
		who->start_busy(3);
	}
        return;
}

void reset()
{
        ::reset();
	delete("objects");
}

void init()
{
        add_action("do_cmds","",1);
}

int valid_leave(object who,string dir)
{
	if( !who->query_temp("maze_xinshou") )
        	return notify_fail("你是怎么混进来的？！\n");
        return ::valid_leave(who,dir);
}

int do_cmds(string arg)
{
        string *nocmds,verb = query_verb();
        nocmds = ({
                "recall","fly","team with","maphere","map","team dismiss",
        });
        if( member_array(verb,nocmds)==-1 )
                return 0;
        write("ok\n");
        return 1;
}
