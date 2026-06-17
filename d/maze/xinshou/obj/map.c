#include <ansi.h>
inherit ITEM;

void create()
{
	set_name("地图",({"xinshou map","map","tu"}));
	if(clonep())
		set_default_object(__FILE__);
        else
        {
                set("unit", "张");
                set("value", 0);
	}
        setup();
}

string long()
{
        object me = this_player();
        object room, maze_main;
        string map;

        if( !me || !living(me) )
                return query("long");

        room = environment(me);
        if( !room ) return query("long");

        maze_main = MAZE_D->query_maze_mainobj(me);
        if( !maze_main ) return query("long");

        map = maze_main->display_common_map(room);
        if( query("maze_title") )
                map = replace_string(map, "迷宫地图：", query("maze_title"));
        map = replace_string(map, REV WHT "  " NOR "表示迷宫入口；", HBWHT "  " NOR "：入口\n");
        map = replace_string(map, REV RED "  " NOR "表示迷宫出口\n", HBRED "  " NOR "：出口\n"BYEL"  "NOR"：宝箱\n"BCYN"  "NOR"：特殊房间\n");
        return map;
}
