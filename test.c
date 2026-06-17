inherit NPC;

void create()
{
    set_name("test", ({"test"}));
    set_level(1);
    set("inquiry", ([
        "test" : (: ask_test :),
    ]));
    setup();
}

int ask_test()
{
    command("say hello");
    return 1;
}
