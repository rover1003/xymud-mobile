mapping autoload;

void clean_up_autoload(){autoload=0;} 

int is_save(object ob)
{
        if( !ob ) return 0;
        if( ob->is_character() ) return 0;
        return 1;
}

int save_autoload()
{
        object *inv;
        int i;
        int idx;

        if( !userp(this_object()) ) return 0;
       	autoload = ([]);
        inv = all_inventory();
        idx = 0;
        for(i=0; i<sizeof(inv); i++)
        {
		if( !is_save(inv[i])) continue;  //只保存指定的物品   
		autoload["" + idx] = ([
			"file" : base_name(inv[i]),
			"num"  : inv[i]->query_amount(),
			"data" : inv[i]->query_entire_dbase(),
			"name" : inv[i]->query("name"),
			"id"   : inv[i]->parse_command_id_list(),
		]);
		idx++;
	}
	return idx;
}

int restore_autoload()
{
        int i,j;
        object ob;
        string file, err, *key, idx;
        mapping data;
        string *indices;

        if( !autoload || !mapp(autoload) ) 
        	return 0;
        indices = keys(autoload);
        for(i=0; i<sizeof(indices); i++)
        {
                idx = indices[i];
                file = autoload[idx]["file"];
                err = catch(ob = new(file));
          	if( err || !ob  ) 
                {
                	CHANNEL_D->do_channel(this_object(),"chat","自动存储物品："+file+" 读取错误。");
                        log_file("autoload", sprintf("Fail to autoload %s of %s, error %s on %s\n",file, this_object()->query("id"), err, ctime(time())));
                        continue;
                }
                if( autoload[idx]["num"]>0 )
                	ob->set_amount(file = autoload[idx]["num"]);
                ob->set_name(file = autoload[idx]["name"],file = autoload[idx]["id"]);
                
                data = file = autoload[idx]["data"];
		key = keys(data);
		for(j=0;j<sizeof(key);j++)
		{
			if( key[j]=="id" || key[j]=="name" || key[j]=="equipped" )
				continue;
			ob->set(key[j],data[key[j]]);						                
                }
                export_uid(ob);
                if( !ob->move(this_object()) )
                {
                	CHANNEL_D->do_channel(this_object(),"chat","自动存储物品："+file+" 读取错误。");
                        log_file("autoload", sprintf("Fail to move autoload %s of %s, on %s\n",file, this_object()->query("id"), ctime(time())));
                	if( ob )  destruct(ob);
                        continue;
                }
        }
 	clean_up_autoload();
 	return i;
}
