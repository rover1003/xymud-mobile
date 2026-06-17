#include <ansi.h>
inherit VRM_SERVER;

void create()
{
        set_inherit_room("/d/maze/xinshou/room");

        set_unique_room(({"/d/maze/xinshou/boss_room"}));
        set_center_room("/d/maze/xinshou/boss_room");

        set_maze_npcs((["/d/maze/xinshou/npc/guai": 1 + random(2)]));

	set_maze_map_color(HIW);
        set_npcs_rate(90);
	set_display_map(2);
        set_maze_long(6);
	set_maze_exit(3);
	set_maze_exittype(1);

        set_entry_dir("south");
        set_link_entry_dir("south");
        set_link_entry_room(__DIR__"enter");

        set_link_exit_dir("north");
        set_link_exit_room(__DIR__"out");

	if( random(2) )
	{
        	set_maze_room_short("砖窑通道");
        	set_maze_room_desc(@LONG
狭窄的通道两旁堆满了废弃的砖瓦，脚下是厚厚的灰尘。空气中弥
漫着霉味和腥臭，偶尔能听到深处传来低沉的嘶吼声。墙壁上渗透
着湿漉漉的水渍，整个环境阴森而压抑。

LONG);
	}
	else
	{
        	set_maze_room_short("窑洞");
        	set_maze_room_desc(@LONG
一个不大的窑洞空间，地上散落着破碎的陶片和砖块。角落里堆着
一些不知名的骨骸，空气中飘荡着一股令人作呕的腐臭味。洞壁布
满了烟熏火燎的痕迹，看来这里曾经被长时间使用过。

LONG);
	}

        set_entry_short("砖窑入口");
        set_entry_desc(@LONG
砖窑入口处堆满了废弃的砖瓦，藤蔓爬满了墙壁。从这里可以听到
窑内深处传来的怪异声响。地面上有一些凌乱的脚印，似乎有东西
在这里进进出出。

LONG);

        set_exit_short("砖窑出口");
        set_exit_desc(@LONG
走出砖窑，阳光洒在身上，让你感到一阵温暖。身后的窑洞依旧散
发着阴森的气息，但你总算是安全回来了。

LONG);

        set_outdoors(1);
        set_maze_refresh(0);
	set_remove_time(3600);
}
