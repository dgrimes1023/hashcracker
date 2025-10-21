#!/bin/bash
exec < lab_hosts

for HOST in `sed 's/ .*$//g' $1 `; do
    SHORTHOST=${HOST%%.cs.ohio.edu}
    echo "=== $HOST / $SHORTHOST"
    ssh -q $HOST uptime      || echo -e "\n\nOOPS: you'll need to fix this:   ssh $HOST \n\n"
    ssh -q $SHORTHOST uptime || echo -e "OOPS: you'll need to fix this:   ssh $SHORTHOST \n\n"
done
exit 0