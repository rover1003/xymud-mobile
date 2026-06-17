// __roominfo.c - Silent room exit info for web client
// Outputs exit data in marker format for server.js interception
// Standard clients never receive this command

int main(object me, string arg)
{
    object room = environment(me);
    mapping exits;
    string *dirs;
    int i;

    if (!room)
        return 0;

    exits = room->query("exits");
    if (!exits || !mapp(exits) || !sizeof(exits))
        return 0;

    dirs = keys(exits);

    // Marker format: @@ROOMINFO@@{json}@@/ROOMINFO@@
    // server.js intercepts and strips this from terminal output
    write("@@ROOMINFO@@{");
    for (i = 0; i < sizeof(dirs); i++) {
        string dir = dirs[i];
        string dest_file = exits[dir];
        object dest;
        string name = "unknown";

        if (dest_file && stringp(dest_file)) {
            dest = load_object(dest_file);
            if (dest) {
                name = dest->query("short") || "unknown";
            }
        }

        if (i > 0) write(",");
        write("\"" + dir + "\":\"" + name + "\"");
    }
    write("}@@/ROOMINFO@@\n");

    return 1;
}
