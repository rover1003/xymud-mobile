#include <ansi.h>
inherit ROOM;
    
void create()
{
	set("short","背阴巷副本");
        set("channel_id","背阴巷副本");
        set("alternative_die",1);
        setup();
}

void alternative_die(object who)
{
        object target;
        string file;
        if( !who )
                return;
        if( userp(who) && !who->query_temp("maze/beiyin") )
        {
                set("alternative_die",0);
                who->die();
                set("alternative_die",1);
                return;
        }
        if( !userp(who) )
        {
                target = who->query_temp("last_damage_from");
                who->clear_condition();
                if( target && present(target,this_object()) 
                 && ( wizardp(target)
                   || (target->query_level()>10&&target->query_level()<25)) ) 
                        who->reward_ob(target);
                if( who )  destruct(who);
                return;                         
        }
        who->powerup(0,1);
        file = sprintf("/data/maze/%s/beiyin/enter.c",who->query("id"));
        if( file_size(file)>0 )
        {
        	who->move(file,2);
		message_vision("

一干杂役七手八脚将血肉模糊的$N抬了过来。一旁的郎中赶紧上前，抢救了半天，才把$N从鬼门关救了回来。。。。

",who);
	}
	else
	{
		tell_object(who,HIG"【副本】背阴巷：地图已被销毁，你退出了副本地图。
"NOR);
		who->delete_temp("maze");
		who->move(sprintf("/d/city/baihu-w%d",1+random(3)),2);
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
	if( !who->query_temp("maze/beiyin") )
        	return notify_fail("你是怎么混进来的？！
");
        return ::valid_leave(who,dir);
}

int do_cmds(string arg)
{
        string *nocmds,verb = query_verb();
        nocmds = ({
                "zhenshens","huhuan","recall","move","maphere","map",
        });
        if( member_array(verb,nocmds)==-1 )
                return 0;
        write("ok
");
        return 1;
}
