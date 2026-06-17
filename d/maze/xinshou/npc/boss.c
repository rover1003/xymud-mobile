#include <ansi.h>
#include <combat.h>
inherit NPC;

void setup_level(int lvl)
{
        set_level(lvl);
        set_skill("unarmed",lvl*10);
        set_skill("dodge",lvl*10);
        set_skill("parry",lvl*10);
        set_temp("weapon_level",3+random(3));
        set_temp("armor_level",3+random(3));
        set("max_kee", 500+lvl*30);
        set("max_sen", 500+lvl*30);
        powerup(0,1);
}

void create()
{
	mapping name;
	string id,n,tmp;
	
	name = NAME_D->random_name("yaoguai");
	n = name["name"];
	n = sprintf("%s",n[0..1])+"兽王";
	id = name["id"][0];
	sscanf(id,"%s %s",id,tmp);
	
	set_name(n,({id,"yeshou","shou","wang"}));
	set("long","一只体型庞大的野兽，眼中闪烁着凶狠的红光。\n");
	set("age", 10+random(10));
	set("race", "野兽");
	set("attitude", "aggressive");
	set("bellicosity",500);
	setup_level(3+random(5));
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
	int succ, money;
	string *file,my_weapon;
	object weapon,ob,who = query_temp("last_damage_from");

	message_vision("\n$N发出一声不甘的怒吼，庞大的身躯轰然倒地。\n",this_object());
	if( !who || !present(who,environment())
	 || !userp(who) || (who->query_level()>15 && !wizardp(who)) )
	{
		destruct(this_object());
		return;
	}

	tell_object(who,HIG"【新手试炼】你打败了"HIR+query("name")+HIG"，获得了额外的奖励！\n"NOR);

	// Boss货币掉落：普通怪掉落10-99文，Boss为3倍
	money = 3 * (10 + random(90));
	who->money_add(money);
	tell_object(who, HIY"【新手试炼】你得到了「"HIR + sprintf("%d", money) + "文"HIG"」。"NOR);

	// Boss必掉装备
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
	}
	else
	{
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
	}
	destruct(this_object());
	return;
}

int is_beast(){ return 1;}
string obj_from(){ return "【新手试炼副本】";}
