inherit NPC;

void create()
{
        set_name("范芦平", ({"fan luping", "fan"}));
        set_level(20);
        set("age", 32);
        set("gender", "男性");
        set("long",
"一个精精瘦瘦的小个子，在练一套拳．\n");
        set("title", "武馆教头");
        set("attitude", "peaceful");

        set("combat_exp", 20000);
        set("daoxing", 5000);

        set("shen_type", 1);
        set("force_factor", 5);
        set_skill("unarmed", 230);
        set_skill("dodge", 230);
        set_skill("force", 230);
        set_skill("parry", 230);
        setup();

        carry_object(0,"cloth",random(2))->wear();
}

int do_listen(string arg)
{
        object me = this_player();
        object ob;
        string topic;

        if( !arg || sscanf(arg, "%s about %s", topic, arg) < 2 )
                return 0;
        if( topic != "fan" && topic != "fan luping" && topic != "范芦平" )
                return 0;

        if( arg == "试炼" )
        {
                if( me->query_level() > 15 )
                {
                        command("say 你现在已经不需要这种初级试炼了，去袁天罡那里看看有什么合适的任务吧。");
                        return 1;
                }
                if( present("shilian ling", me) )
                {
                        command("say 你手里不是已经有试炼令了吗？使用 enter door 就能进入废弃砖窑。");
                        return 1;
                }
                if( time() < me->query_temp("maze_xinshou") + 1800 )
                {
                        int wait = (me->query_temp("maze_xinshou") + 1800 - time()) / 60 + 1;
                        command("say 你体力尚未恢复，还需等待" + wait + "分钟才能再次试炼。");
                        return 1;
                }
                ob = new("/d/maze/xinshou/obj/door");
                if( ob && ob->move(me) )
                {
                        command("say 好！最近城南的废弃砖窑有些不干净的东西，你拿这试炼令去历练一番吧。");
                        tell_object(me, "范芦平递给你一枚试炼令。\n");
                        command("say 进入后使用 enter door 即可进入砖窑，切记小心行事！");
                }
                else
                {
                        command("say 你身上东西太多了，先腾出些地方再来找我。");
                }
                return 1;
        }
        return 0;
}

void init()
{
        add_action("do_listen", "ask");
}
