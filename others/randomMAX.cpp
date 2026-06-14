int RolaDado(void){
    int r = rand();
    if(r < RAND_MAX/6) return 1;
    else if(r < 2 * RAND_MAX/6) return 2;
    else if(r < 3 * RAND_MAX/6) return 3;
    else if(r < 4 * RAND_MAX/6) return 4;
    else if(r < 5 * RAND_MAX/6) return 5;
    else return 6;
}
