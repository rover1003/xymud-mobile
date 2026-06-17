#include <ansi.h>
inherit ITEM;
void create() {
    set_name("tmp_clear",({"tmp_clear"}));
    setup();
}
void init() {
    object ob;
    ob = find_player("chao");
    if(ob) {
        ob->delete("maze/xinshou");
        ob->delete_temp("maze");
        ob->save();
        tell_object(ob,"副本冷却已清除。
");
    }
    destruct(this_object());
}
