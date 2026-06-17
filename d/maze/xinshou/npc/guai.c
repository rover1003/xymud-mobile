#include <ansi.h>
#include <combat.h>
inherit NPC;

void setup_level(int lvl)
{
	set_level(lvl);
	set_skill("unarmed",lvl*10);
	set_skill("dodge",lvl*10);
	set_skill("parry",lvl*10);
	set_temp("weapon_level",1+random(2));
	set_temp("armor_level",1+random(2));
	set("max_kee", 200+lvl*20);
	set("max_sen", 200+lvl*20);
	powerup(0,1);
}

void create()
{
	mapping name;
	string id,n,tmp;
	
	name = NAME_D->random_name("yaoguai");
	n = name["name"];
	id = name["id"][0];
	sscanf(id,"%s %s",id,tmp);
	
	set_name(n,({id,"yeshou","shou"}));
	set("long","一只低级的野兽，浑身上下散发着腥臭的气息。\n");
	set("age", 3+random(5));
	set("race", "野兽");
	set("attitude", "aggressive");
	set("bellicosity",300);
	setup_level(1);
	setup();
}

string query_maze_file(){return "xinshou";}

void init()
{
	object me;
	int lvl;
	
	me = this_player();
	if( userp(me) && !query("level_scaled") )
	{
		set("level_scaled", 1);
		lvl = me->query_level() - 3 + random(7);
		if( lvl < 1 ) lvl = 1;
		if( lvl > 10 ) lvl = 10;
		setup_level(lvl);
	}
}

void dies()
{
	string *file,my_weapon,str;
	object weapon,ob,xin,who = query_temp("last_damage_from");
	int money;

	message_vision("\n$N惨叫一声，倒在地上抽搐了几下就死了。\n",this_object());
	if( !who || !present(who,environment())
	 || !userp(who) || (who->query_level()>15 && !wizardp(who)) )
	{
		destruct(this_object());
		return;
	}

	// 货币掉落 10-99文
	money = 10 + random(90);
	who->money_add(money);
	tell_object(who, HIY"【新手试炼】你得到了「"HIR + sprintf("%d", money) + "文"HIG"」。\n"NOR);

	if( random(who->query_kar()+random(who->query_per()))>10 )
	{
		if( !objectp(xin=present("xinshou map",who)) )
		{
			xin = new("/d/maze/xinshou/obj/map");
			str = MAZE_D->query_maze_mainobj(this_object())->display_common_map(environment());
			str = replace_string(str,"迷宫地图：","  新手试炼地图：");
			str = replace_string(str,REV WHT "  " NOR "表示迷宫入口；",HBWHT "  " NOR "：入口\n");
			str = replace_string(str,REV RED "  " NOR "表示迷宫出口\n",HBRED "  " NOR "：出口\n"BYEL"  "NOR"：宝箱\n"BCYN"  "NOR"：特殊房间\n");
			xin->set("long",str);
			xin->set("maze_title","  新手试炼地图：");
			if( !xin->move(who) )
			{
				destruct(xin);
				tell_object(who,HIR"【新手试炼】你的背包满了。\n"NOR);
			}
			else	tell_object(who,HIG"【新手试炼】你得到了 「"HIY"地图"HIG"」。\n"NOR);
		}
	}

	//装备掉落（同tupo10）
	weapon = who->query_temp("weapon");
	if( !weapon )
		my_weapon = "unarmed";
	else	my_weapon = weapon->query("skill_type");

	if( random(4)==0 )
	{
		ob = new("/d/obj/nweapon/"+my_weapon);
		ob->init_weapon(this_object());
		if( ob->move(who) )
			tell_object(who,HIC"【新手试炼】你得到了"+ob->short()+HIC"。\n"NOR);
		else
		{
			if( ob ) destruct(ob);
			tell_object(who,HIY"【新手试炼】你的背包满了。\n"NOR);
		}
		destruct(this_object());
		return;
	}
	if( random(3)==0 )
		file = ({"armor","cloth","pifeng",});	
	else if( random(4)==0 )
		file = ({"neck","ring","hand",});
	else if( random(2)==0 )
		file = ({"armor","cloth","kui","pifeng","shield","shoes",});
	else	file = ({"armor","cloth","hand","kui","neck","pifeng","ring","shield",
			"shoes","waist","wrists",
		});
	ob = new("/d/obj/narmor/"+file[random(sizeof(file))]);
	ob->init_armor(this_object());
	if( ob->move(who) )
		tell_object(who,HIC"【新手试炼】你得到了"+ob->short()+HIC"。\n"NOR);
	else
	{
		if( ob ) destruct(ob);
		tell_object(who,HIY"【新手试炼】你的背包满了。\n"NOR);
	}
	destruct(this_object());
	return;
}

int is_beast(){ return 1;}
string obj_from(){ return "【新手试炼副本】";}
