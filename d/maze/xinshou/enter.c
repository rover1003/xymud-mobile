inherit ROOM;

void create()
{
	set("short", "【新手试炼】入口");
	set("long", @LONG
砖窑入口处堆满了废弃的砖瓦，藤蔓爬满了墙壁。从这里可以
听到窑内深处传来的怪异声响。你握紧了手中的武器，深吸一
口气，准备进去一探究竟。
LONG);
	set("no_magic",1);
	set("no_fight",1);
	set("exits", ([
		"enter" : __DIR__"maze/entry",
	]));
	set("channel_id","新手试炼");
	set("alternative_die",1);
	setup();
}

int valid_leave(object who,string dir)
{
	if( !who->query_temp("maze_xinshou") )
		return notify_fail("你是怎么混进来的？！\n");
	return ::valid_leave(who,dir);
}

void init()
{
	object ob;
	if( !present("wuguan dizi", this_object()) )
	{
		ob = new("/d/maze/xinshou/npc/worker");
		if( ob ) ob->move(this_object());
	}
}
