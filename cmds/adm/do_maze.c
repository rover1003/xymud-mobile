#include <ansi.h>
inherit F_CLEAN_UP;
int main(object me, string arg) {
    object ob;
    ob = find_player("chao");
    if(ob) {
        ob->delete("maze");
        ob->delete_temp("maze");
        ob->save();
        write("done
");
    } else write("chao not online
");
    return 1;
}
