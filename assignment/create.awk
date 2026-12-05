{
    if(NR == 1)
    {
        n = $1
    }
    else
    {
        sysid = $1
        m2_cap = $4

        system("mkdir -p " sysid)

        if(system("[ -f " sysid "/m2 ]") != 0)
        {
            system("truncate -s " m2_cap " " sysid "/m2")
        }
    }
}
