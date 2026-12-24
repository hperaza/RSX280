# Path to Linux utilities
ZXCC   = zxcc
VOL180 = ../../Tools/linux/vol180/vol180

# Path to CP/M utilities
ZSM4   = ../../Tools/cpm/zsm4.com
TKB    = ../../Tools/cpm/tkb.com

.PREFIX:
.PREFIX: .mac .rel

SRCS   = teco.mac \
	 tecini.mac \
	 tecdat.mac \
	 ttyout.mac \
	 scope.mac \
	 screen.mac \
	 misc.mac \
	 cclcmd.mac \
	 cpmio.mac \
	 rsxio.mac

OBJS  = $(SRCS:.mac=.rel)

all: teco.com teco.tsk

$(OBJS): %.rel: %.mac *.inc
	$(ZXCC) $(ZSM4) -"="$</l

teco.com: $(OBJS)
	@echo -e "teco/of:com,teco-cpm,teco-cpm=tecini,teco,&\r" > build.cmd
	@echo -e "ttyout,scope,screen,cpmio,misc,tecdat,cclcmd" >> build.cmd
	$(ZXCC) $(TKB) -"@build.cmd"
	@rm build.cmd

teco.tsk: $(OBJS) syslib.lib
	@echo -e "teco/of:tsk,teco-rsx,teco-rsx=tecini,teco,&\r" > build.cmd
	@echo -e "ttyout,scope,screen,rsxio,misc,syslib/lb,tecdat,&\r" >> build.cmd
	@echo -e "cclcmd/ext=10000/task=...tec/ident=V39.00/&\r" >> build.cmd
	@echo -e "pri=55/asg=ti:1,sy:2-8,lb:9" >> build.cmd
	$(ZXCC) $(TKB) -"@build.cmd"
	@rm build.cmd

copy: teco.tsk
	@echo "cd test" > cp.cmd
	@echo "delete teco.tsk" >> cp.cmd
	@echo "delete teco.ini" >> cp.cmd
	@echo "delete vtedit.tec" >> cp.cmd
	@echo "delete pi.tec" >> cp.cmd
	@echo "delete pi.tes" >> cp.cmd
	@echo "delete brainfuck.tec" >> cp.cmd
	@echo "delete hello.bf" >> cp.cmd
	@echo "delete fibo.bf" >> cp.cmd
	@echo "import teco.tsk teco.tsk /c" >> cp.cmd
	@echo "import teco.ini teco.ini" >> cp.cmd
	@echo "import vtedit.tec vtedit.tec" >> cp.cmd
	@echo "import tests/pi/pi314.tec pi.tec" >> cp.cmd
	@echo "import tests/pi/pi314.tes pi.tes" >> cp.cmd
	@echo "import tests/bf/bf2.tec brainfuck.tec" >> cp.cmd
	@echo "import tests/bf/hello.bf hello.bf" >> cp.cmd
	@echo "import tests/bf/fibo.bf fibo.bf" >> cp.cmd
	@echo "dir" >> cp.cmd
	@echo "quit" >> cp.cmd
	$(VOL180) ../../cf-partition.img < cp.cmd
	@rm cp.cmd

clean:
	rm -f $(OBJS) teco.com teco.tsk build.cmd *.sym *.prn *.map core *~ *.\$$\$$\$$
