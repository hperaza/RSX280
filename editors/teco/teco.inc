; Prefix file for TECO assembly

	IFNDEF	NO$EXT
	
	extrn	INITC,INITL,CCLPRC,CCLPRL,TYPTAB,GETABL,STACK,OPSYS
	extrn	MYTER,MYUIC,ZCLEAR,ZSIZE,TABCNT,BUFPT,CCLFLG,TTLNSZ
	extrn	CORSIZ,INFLG,OUTFLG,ENFLAG,CTZCNT,CTOFLG,CTCFLG,CTCXIT
	extrn	CHRFLG,STRING,STRNGL,TIMBUF,TYOBUF,TYOBL,ENVER,TE.INI
	extrn	PDL,SCHBUF,FILBUF,TAGBUF

	extrn	RWSTART,RWSIZE,SCANP,MPDL,QCMND,LCLSIZ,ITRST,ITRCNT,NOPR
	extrn	NACC,NFLG,N,M,OFLG,CFLG,CLNF,QFLG,OSCANP,QUOTE,QNMBR,QLENGT
	extrn	CNDN,NP,PST,TEMP,TEMP2,TFLG,PCNT,REPFLG,CLRSIZ,P,QBASE
	extrn	NMRBAS,ERRPOS,LSCHSZ,EVFLAG,EUFLAG,ETYPE,ESFLAG,EHELP,EDIT
	extrn	SFLG,IFLG,FFFLAG,EOFLAG,NWATCH,CRTYPE,OUTDNE,SYMSPC,INDIR
	extrn	INPNTR,OUPNTR,TXSTOR,ZMAX,ZZ,QRSTOR,QMAX,QZ,CURFRE,QARRAY
	extrn	QPNTR,QLCMD,TECOSP,TECOPD,TECOJP
	
	extrn	SRWSTRT,SRWSIZ,OUTCHR,OUTBLN,WCLEAR,WSETSZ,BUINDX,CURPOS
	extrn	CURABS,CURLIN,CURCOL,GRPON,MRKLOW,MRKHGH,MRKON,RTMOST
	extrn	OVRPOS,BUSTRT,NUMCHR,LINPTR,SVSTRT,INITFL,TOPDOT,HLDFLG
	extrn	PRELIN,PRECOL,MRKFLG,SCROLN,SRGSIZ,SEEALL,VTSIZE,HTSIZE
	extrn	MAPSIZ,MAPPTR,CHCKBP
	
	ENDIF

FALSE	equ	0
TRUE	equ	NOT FALSE

; If the symbol E$$TXT is defined as non-zero, then all error calls
; (including those from TECOIO) pass a null-terminated ASCII string
; to explain the error. If the symbol E$$TXT is defined as zero, then
; no ASCII strings need be passed and no explanations are ever given.

E$$TXT	equ	TRUE

; Macro to convert 3 ASCII characters into a single RAD-50 word.

RAD50	MACRO	string
..i	aset	3
..r	aset	0
	IRPC	x,<string>
..c	aset	'&x'
	IF	(..c ge 'a') and (..c le 'z')
..c	 aset	..c and 5Fh
	ENDIF
	IF	(..c ge 'A') and (..c le 'Z')
..c	 aset	..c - 100o
	ELSE
	 IF	(..c ge '0') and (..c le '9')
..c	  aset	..c - 22o
	 ELSE
	  IF	(..c eq ' ')
..c	   aset	0
	  ELSE
	   ERROR ;Bad Radix-50 character
	  ENDIF
	 ENDIF
	ENDIF
..r	aset	..r * 50o + ..c
..i	aset	..i - 1
	IF	..i eq 0
	dw	..r
..i	aset	3
..r	aset	0
	ENDIF
	ENDM
	IF	..i ne 3
	ERROR	;Bad number of Radix-50 characters
	ENDIF
	ENDM

; Macro to call general register save routine. SAVE does a coroutine
; return so that a ret instruction will do a proper restore and return.

SAVE	MACRO
	extrn	SAVREG
	call	SAVREG
	ENDM

; Macro to generate a message string and a pointer to it.

MESSAG	MACRO	TEXT
	dseg
$$$$$$	defl	$
	cseg
	 dw	$$$$$$
	dseg
	 db	TEXT,0
	cseg
	ENDM

; Macro to generate an error message code, an optional explanation string,
; and a call to the error processsing routine.

ERROR	MACRO	NUM,TEXT,STRING
	IFNDEF	$E$&NUM
$E$&NUM:
	ENDIF
	public	$E$&NUM
	IF	($-$E$&NUM) GE 126
	 jp	$E$&NUM
	EXITM
	ENDIF
	IF	$ NE $E$&NUM
	 jr	$E$&NUM
	EXITM
	ENDIF

	IF	E$$TXT
	IFNB	<STRING>
	 call	ERRORS
	  RAD50	<NUM>
	MESSAG	<TEXT>
	EXITM
	ENDIF
$$$R50	defl	0
	IRPC	CHR,<NUM>
$$$R50	defl	$$$R50*40q+('&CHR'-('A'-1))
	ENDM
	IF	($$$R50 AND 177740q) EQ ('N'-('A'-1)*40q+'A'-('A'-1)*40q+0)
	call	ERRORA
$$$L	defl	1
	IRPC	CHR,<NUM>
	IF	$$$L EQ 3
	  db	'&CHR'-('A'-1)
	ENDIF
$$$L	defl	$$$L+1
	ENDM
$$$L	defl	0
	IRPC	N,<TEXT>
$$$L	defl	$$$L+1
	ENDM
	IF	$$$L EQ	17
	IRPC	CHR,<TEXT>
	IF	$$$L EQ	2
	  db	'&CHR'
	ENDIF
$$$L	defl	$$$L-1
	ENDM
	EXITM
	ENDIF
	IF	$$$L EQ	24
	IRPC	CHR,<TEXT>
	IF	$$$L EQ	6
	  db	'&CHR'-100q
	ENDIF
$$$L	defl	$$$L-1
	ENDM
	EXITM
	ENDIF
	.ERROR	; NUM ERROR IN ILLEGAL FORMAT!!
	  db	'?'
	EXITM
	ENDIF
	IF	($$$R50 AND 176037q) EQ ('I'-('A'-1)*40q+0*40q+'C'-('A'-1))
	 call	ERRORC
$$$L	defl	1
	IRPC	CHR,<NUM>
	IF	$$$L EQ	2
	  db	'&CHR'-('A'-1)*5
	ENDIF
$$$L	defl	$$$L+1
	ENDM
$$$L	defl	0
	IRPC	N,<TEXT>
$$$L	defl	$$$L+1
	ENDM
	IF	$$$L EQ	21
	IRPC	CHR,<TEXT>
	IF	$$$L EQ	12
	  db	'&CHR'
	ENDIF
$$$L	defl	$$$L-1
	ENDM
	EXITM
	ENDIF
	IF	$$$L EQ	30
	IRPC	CHR,<TEXT>
	IF	$$$L EQ	18
	  db	'&CHR'-100q
	ENDIF
$$$L	def	$$$L-1
	ENDM
	EXITM
	ENDIF
	.ERROR	; NUM ERROR IN ILLEGAL FORMAT!!
	  db	'?'
	EXITM
	ENDIF

	 call	ERRMSG
	  RAD50	<NUM>
	MESSAG	<TEXT>
	ELSE
	 call	ERRMSG
	  RAD50	<NUM>
	ENDIF
	ENDM

; Character definitions

NUL	equ	00h	; null
CTRLC	equ	03h	; ^C
BEL	equ	07h	; ding
BS	equ	08h	; backspace
TAB	equ	09h	; horizontal TAB
LF	equ	0Ah	; line feed
VT	equ	0Bh	; vertical TAB
FF	equ	0Ch	; form feed
CR	equ	0Dh	; carriage return
CTRLZ	equ	1Ah	; ^Z
ESC	equ	1Bh	; escape (also called "alt mode")
SPACE	equ	20h	; space
APS	equ	"'"	; apostrophe
LAB	equ	'<'	; left angle bracket
EQUAL	equ	'='	; equal sign
RAB	equ	'>'	; right angle bracket
UND	equ	'_'	; underscore (also called "back arrow")
GRV	equ	'`'	; accent grave
LCB	equ	'{'	; left curly bracket
VBR	equ	'|'	; vertical bar
RCB	equ	'}'	; right curly bracket
TDE	equ	'~'	; tilde
DEL	equ	7Fh	; delete (also called "rubout")

; Size of memory buffers

PDLSIZ	equ	128	; size of push-down list
SCHSIZ	equ	128	; size of search buffer
FILSIZ	equ	132	; size of file name buffer (also max cmd length)
TAGSIZ	equ	128	; size of tag buffer
MBFSIZ	equ	1024	; minimum size for text buffer and Q-regs storage

; ET (Edit Typeout) bits

T0$BIN	equ	0	; output in binary (image) mode
T0$CRT	equ	1	; do scope rubout and ^U
T0$LC	equ	2	; accept lowercase input
T0$NCH	equ	3	; no echo during input for ^T
T0$CCO	equ	4	; cancel ^O before output
T0$CKE	equ	5	; return -1 on ^T if no input ready
T0$DET	equ	6	; detach and detached terminal flag
T0$XIT	equ	7	; exit on errors, no messages
T1$TRU	equ	0	; truncate long output lines
T1$IAS	equ	1	; interactive scope available for "watch"
T1$RFS	equ	2	; refresh scope available for "watch"
T1$8BT	equ	4	; terminal is an 8-bit terminal
T1$GRV	equ	5	; accept "`" as escape during command input
T1$CC	equ	7	; allow program to trap ^C

; ED (EDit mode) bits

D0$CTL	equ	0	; don't allow '^' as meaning character in search strings
D0$YNK	equ	1	; no yank protection, yanks can clobber text buffer
D0$EXP	equ	2	; don't allow arbitrary expansions (small-buffer TECO)
D0$SRH	equ	4	; don't reset '.' on search failure
D0$IMD	equ	5	; allow immediate-mode commands
D0$INC	equ	6	; only move '.' by 1 on iterative search failures
D0$WCH	equ	7	; don't do automatic W command before prompt

; Q-register numbers

NUMQRG	equ	('Z'-'A'+1)+('9'-'0'+1)	; number of Q-regs per group (A-Z, 0-9)
AULQRG	equ	NUMQRG+1	; auxiliary register for local save/restore
LCLQRG	equ	AULQRG+1	; local-level Q-regs .A-.Z, .0-.9
AUXQRG	equ	LCLQRG+NUMQRG	; auxiliary register for Q-reg push/pop
CMDQRG	equ	AUXQRG+1	; command register

; LUN usage

TTYLUN	equ	1	; console TTY
CMDLUN	equ	2	; indirect command file input
INLUN	equ	3	; input file
OUTLUN	equ	4	; output file
INLUN2	equ	5	; secondary input file
OULUN2	equ	6	; secondary output file
TDRLUN	equ	7	; LUN for temp directory
ENLUN	equ	8	; LUN for EN operations
MOLUN	equ	9	; LUN for I/O error interpretation

TTYEFN	equ	4	; EFN for TTY I/O
KILEFN	equ	5	; EFN for I/O kill operations
ATTEFN	equ	6	; EFN for attach/detach operations
UCEFN	equ	7	; unsolicited char EFN
FILEFN	equ	8	; EFN for file I/O

; WATCH stuff

WATCH	defl	TRUE	; include "watch" support
SCROLL	defl	TRUE	; include scroll support
IMMEDC	defl	TRUE	; include immediate mode
CRTMAX	equ	10	; maximum legal scope type is 10

