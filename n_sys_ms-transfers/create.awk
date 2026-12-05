NR == 1 {
    n = $1
}
NR > 1 {
    id = $1
    system("mkdir -p " id)
    system("touch " id "/eb")
    system("touch " id "/bm")
    system("touch " id "/ub")
    system("touch " id "/bu")
}
