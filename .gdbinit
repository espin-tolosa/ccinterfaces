set pagination off
set confirm off
set verbose off
set print thread-events off
set print inferior-events off

define hexdump
    set $base = (unsigned char*)$arg0
    set $size = sizeof($arg0)
    set $i = 0

    info symbol $base

    while $i < $size
        printf "%p <%s+0x%02x>: ", $base + $i, "$arg0", $i

        set $j = 0
        while $j < 16
            printf "0x%02x ", $base[$i + $j]
            set $j = $j + 1
        end

        printf "\n"
        set $i = $i + 16
    end
end

break main

run
