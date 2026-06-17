inherit F_VENDOR_SALE;

void create()
{
	set_name("李玉娘", ({"li yuniang", "li"}));
	set("age", 28);
	set_level(5);
	set("gender", "女性");
	set("long","李玉娘是袁天罡的老婆，现在正为着街道不宁而犯愁呢。\n");
	set("attitude", "friendly");
	set("per", 25);
	set("shen_type", 1);
	set_skill("unarmed", 20);
	set_skill("parry", 20);
	set_skill("dodge", 40);
	set("vendor_goods", ([
		"yao"       : "/d/obj/drug/jinchuang",
		"wan1"      : "/d/obj/drug/buxuewan",
		"wan2"      : "/d/obj/drug/ningxuewan",
		"san1"      : "/d/obj/drug/qingxinsan",
		"san2"      : "/d/obj/drug/dingshensan",
		"dan"       : "/d/qujing/tianzhu/obj/dan",
	]) );
	setup();
	carry_object("/d/obj/cloth/pink_cloth")->wear();
}
