inherit F_VENDOR_SALE;

void create()
{
	set_name("武馆弟子", ({"wuguan dizi", "dizi"}));
	set("gender", "男性");
	set("age", 20);
	set("long", "范芦平派来保护玩家的新手试炼武馆弟子。\n");
	set("attitude", "friendly");
	set_skill("unarmed", 50);
	set_skill("parry", 50);
	set_skill("dodge", 30);
	set_skill("force", 50);
	map_skill("unarmed", "unarmed");
	map_skill("parry", "unarmed");
	map_skill("dodge", "xiaoyaoyou");
	map_skill("force", "xinxing-force");
	set("vendor_goods", ([
		"wan"     : "/d/obj/drug/buxuewan",
		"san"     : "/d/obj/drug/qingxinsan",
		"dan"     : "/d/qujing/tianzhu/obj/dan",
	]) );
	setup();
}

void die()
{
	powerup(0,1);
}

void unconcious()
{
	die();
}

void kill_ob(object who)
{
	message_vision("$N摇了摇头。\n",this_object());
	this_object()->remove_killer(who);
	who->remove_killer(this_object());
}
