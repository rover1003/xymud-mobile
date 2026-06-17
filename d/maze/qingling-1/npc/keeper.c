inherit F_VENDOR_SALE;

void create()
{
	set_name("守陵卫", ({"shou ling wei", "wei"}));
	set("gender", "男性");
	set("age", 35);
	set("long", "始皇陵的守陵卫，负责为探险者提供药品。\n");
	set("attitude", "friendly");
	set_skill("unarmed", 40);
	set_skill("parry", 40);
	set_skill("dodge", 30);
	set("vendor_goods", ([
		"yao"       : "/d/obj/drug/jinchuang",
		"wan1"      : "/d/obj/drug/buxuewan",
		"wan2"      : "/d/obj/drug/ningxuewan",
		"wan3"      : "/d/obj/drug/huanhunwan",
		"san1"      : "/d/obj/drug/qingxinsan",
		"san2"      : "/d/obj/drug/dingshensan",
		"san3"      : "/d/obj/drug/anshensan",
		"dan"       : "/d/qujing/tianzhu/obj/dan",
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
