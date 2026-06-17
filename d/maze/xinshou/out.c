inherit ROOM;

void create()
{
	set("short", "【新手试炼】出口");
	set("long", @LONG
走出砖窑，阳光洒在身上，让你感到一阵温暖。身后的窑洞依
旧散发着阴森的气息，但你总算是安全回来了。
LONG);
	set("outdoors", "changan");
	set("no_magic",1);
	set("no_fight",1);
	set("exits", ([
		"south" :__DIR__"maze/exit",
		"out": "/d/city/wuguan",
	]));
	set("channel_id","新手试炼");
	set("alternative_die",1);
	setup();
}

void init()
{
	add_action("do_cmds","",1);
}

int valid_leave(object who, string dir)
{
	if (dir == "out") {
		MAZE_D->remove_maze(who, who->query_temp("maze_dir"));
		who->delete_temp("maze");
		who->delete_temp("maze_dir");
		who->remove_all_enemy(1);
		who->remove_all_killer();
	}
	return ::valid_leave(who, dir);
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

