// 测试地图输出
// 在游戏中 wizard 执行: call /d/maze/beiyin/test_map.c->show()
#include <ansi.h>

void show()
{
    object room, maze_obj;
    string str;
    int i, len;
    
    room = environment(this_player());
    if (!room) { write("no env\n"); return; }
    
    maze_obj = MAZE_D->query_maze_mainobj(room);
    if (!maze_obj) { write("no maze obj\n"); return; }
    
    str = maze_obj->display_common_map(room);
    
    write("=== RAW MAP (first 500 chars) ===\n");
    len = strlen(str);
    if (len > 500) len = 500;
    for (i = 0; i < len; i++) {
        write(sprintf("%c", str[i]));
    }
    write("\n=== END ===\n");
    write("Total length: " + strlen(str) + "\n");
    
    // Check key characters
    write("Has '*': " + (strsrch(str, "*") >= 0 ? "YES pos=" + strsrch(str, "*") : "NO") + "\n");
    write("Has star U+2605: " + (strsrch(str, "\u2605") >= 0 ? "YES pos=" + strsrch(str, "\u2605") : "NO") + "\n");
    write("Has '迷宫地图': " + (strsrch(str, "\u8ff7\u5bab\u5730\u56fe") >= 0 ? "YES" : "NO") + "\n");
    
    // Find first newline positions to check line lengths
    write("\nLine lengths:\n");
    int nl_pos = 0;
    int line_num = 0;
    int last_nl = -1;
    for (i = 0; i < strlen(str); i++) {
        if (str[i] == '\n') {
            write(sprintf("Line %d: len=%d\n", line_num, i - last_nl));
            last_nl = i;
            line_num++;
            if (line_num > 15) break;
        }
    }
}
