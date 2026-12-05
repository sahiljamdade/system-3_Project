BEGIN {
    system("rm -f pids")
}

NR == 1 {
    n = $1
}

NR > 1 {
    id = $1
    port = $2

    system("./ear " id " " port " > /dev/null 2>&1 & echo $! >> pids")
    system("./mouth " id " > /dev/null 2>&1 & echo $! >> pids")
    system("./brain " id " > /dev/null 2>&1 & echo $! >> pids")
}
