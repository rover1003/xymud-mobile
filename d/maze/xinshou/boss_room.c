#include <ansi.h>
inherit "/d/maze/xinshou/room";

void create()
{
	set("short", "砖窑深处");
	set("long",@LONG
这里是砖窑的最深处，空间比外面宽敞许多。地上散落着大量
的骨头和破碎的衣物，空气中弥漫着浓重的腥臭味。角落里一
个巨大的黑影蜷缩着，似乎被你的闯入惊醒了。
LONG);
        set("alternative_die",1);
        setup();
}

void guai(object who)
{
	object npc;
	if( !query("guai") )
		return;
	npc = new("/d/maze/xinshou/npc/boss");
	if( npc->move(this_object()) )
	{
		message_vision("\n$N从阴影中猛地窜了出来！\n\n",npc);
		npc->powerup(0,1);
		if( who && present(who,this_object()) )
			npc->kill_ob(who);
	}
}

void init()
{
	add_action("do_cmds","",1);
	if( userp(this_player()) )
	{
		if( !query("guai") )
		{
			set("guai",1);
			call_out("guai",3,this_player());
		}
	}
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
                "zhenshens","huhuan","recall","fly","team with",
                "move","maphere","map",
        });
        if( member_array(verb,nocmds)==-1 )
                return 0;
        write("ok\n");
        return 1;
}
