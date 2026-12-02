    Before handling the actual databse and why do we need i tried to build dead simple in disk kv pair and identify thier bottleneck
    only function of it is get and put

    So after building i have put 1M kv pair in it so 
    put 1m took --> 0.927 because it have yet flushed into disk its in memeory that why this very fast 
    get 1 record --->  0.521 seconds
    get 1M th record--->  0.544 seconds
    Bottlneck
    get 1st or last record isnt affecting the time its because both will scan whole record everytime therefore the time is almost same 
    Evry lookup will take 0.5s and if 1000 look up 8 min 
    if i delete somthing it leaves a empty line in between which will give me problme in file and can indulge while parsing 
    there should be somehing which has offset or value so that i can know whhere can i append the data directly without actually loading the entire dataset 
