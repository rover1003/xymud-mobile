inherit F_VENDOR_SALE;

void create()
{
	set_name("和尚", ({"he shang", "monk"}));
	set("gender", "男性");
	set("age", 40);
	set("long", "小雁塔的护院和尚，负责为香客提供药品。\n");
	set("attitude", "friendly");
	set_skill("unarmed", 30);
	set_skill("parry", 30);
	set_skill("dodge", 20);
	set("vendor_goods", ([
		"yao"       : "/d/obj/drug/jinchuang",
		"wan"       : "/d/obj/drug/huanhunwan",
		"san"       : "/d/obj/drug/anshensan",
		"dan"       : "/d/qujing/tianzhu/obj/dan",
	]) );
	setup();
	carry_object("/d/obj/cloth/cloth")->wear();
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
