set +x
cd /home/iceman/Developer/games/rogue/crawl-4.0b26-c/build_device
pwd
make
cd /home/iceman/Developer/games/rogue/crawl-4.0b26-c
pwd
rm crawl.zip
zip -r crawl.zip crawl.pdx
scp crawl.zip 192.168.1.22:~/
# ssh 192.168.1.22