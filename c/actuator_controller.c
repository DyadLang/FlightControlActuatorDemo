#include "actuator_controller.h"


// ── Global constants ──
// cppcheck-suppress misra-c2012-8.9 ; generated global constant
static const uint64_t global_Math_JU_MASK = 4503599627370495ULL;
// cppcheck-suppress misra-c2012-8.9 ; generated global constant
static const double global_Math_Inf = INFINITY;
// cppcheck-suppress misra-c2012-8.9 ; generated global constant
static const uint64_t global_Math_JL_CONST = 4323455642275676160ULL;
// cppcheck-suppress misra-c2012-8.9 ; generated global constant
static const uint64_t global_Math_JU_CONST = 4607182418800017408ULL;
// cppcheck-suppress misra-c2012-8.9 ; generated global constant
static const NTuple256_u64 global_Math_J_TABLE = { { 0ULL, 12303846392473500862ULL, 11195973127743681333ULL, 12344403309522256512ULL, 12520056005074583648ULL, 7304899980040453068ULL, 12078727961980600196ULL, 9565731780392539313ULL, 10191744572729951604ULL, 11894117709748379528ULL, 12164346199093933789ULL, 9448688169415518262ULL, 7025764149530827720ULL, 11867146362701613023ULL, 10466539526536229763ULL, 9642393476966332697ULL, 10997989681428793615ULL, 10732290054516141189ULL, 10381022069255194615ULL, 11678071582277328363ULL, 4625447420914028962ULL, 11939306105716320708ULL, 12556312179566891802ULL, 10178424536259044158ULL, 11858280192349985616ULL, 11646624040178559669ULL, 12641932623471194571ULL, 12574391730128946346ULL, 11988936915159690719ULL, 12182604871342436653ULL, 9385882710664646225ULL, 6409016600702337986ULL, 12362788587723116922ULL, 8111403855127100352ULL, 12065577679702494697ULL, 10710007579808324911ULL, 10255157441686653813ULL, 10930710846431791644ULL, 11768393874257763539ULL, 10376795123129785451ULL, 11385615010083944874ULL, 11854002978546794534ULL, 12038664207378209052ULL, 11673886318663355980ULL, 10214733757590703318ULL, 10615567879815866393ULL, 9413120571991776406ULL, 10174242739096982225ULL, 11074976532147823160ULL, 9998630126381831178ULL, 9998644069258143295ULL, 10656183595533520501ULL, 9417707716591385821ULL, 11385794810345283369ULL, 11732586076357092224ULL, 12340586158971009903ULL, 9660958551922695905ULL, 11768657387191340818ULL, 12660384361596246415ULL, 11921808309523782446ULL, 10377087962887488267ULL, 11318354649400219017ULL, 8197374510970580822ULL, 12583894990418970730ULL, 9724123708585522965ULL, 9895275015235875581ULL, 9985361567963469873ULL, 11660715229002132017ULL, 10602383955810588415ULL, 12331780891652389420ULL, 12187680422306684912ULL, 12174184382061250618ULL, 11881465204933568970ULL, 11746372054887069001ULL, 11579753747680974949ULL, 11755409052496117998ULL, 12485007151928287222ULL, 10755639895376293108ULL, 11566302869331355876ULL, 9215438945652695411ULL, 10003584003142202402ULL, 12196852185373102452ULL, 11823068621115785243ULL, 10075687211734900772ULL, 12611229089319562793ULL, 11805100084843595401ULL, 12359058209394174102ULL, 9837057830124042708ULL, 5229890865167698221ULL, 12570773753524900401ULL, 11282759797853454423ULL, 11665581346063594038ULL, 8341940443189165264ULL, 12327641777892929233ULL, 11080160388062893022ULL, 12372709230655682518ULL, 9026550499758189095ULL, 10400164221162078484ULL, 11017173248100916493ULL, 11917909094613691390ULL, 11935939457328164006ULL, 8801450124166640110ULL, 12116115500800370241ULL, 12422376369868984046ULL, 12386363710893805441ULL, 9769788509190008103ULL, 12152208937740767758ULL, 12071160414112125137ULL, 11075881210238805978ULL, 12080200285149119694ULL, 9409582108476164093ULL, 11819024355948431307ULL, 10823745329720480809ULL, 11692956593936693762ULL, 4343098583035758263ULL, 11643450204926610322ULL, 11215624911327142216ULL, 12215440744803789680ULL, 11963255927193656328ULL, 11404826380367427316ULL, 11976800385579505028ULL, 10972514566903769597ULL, 12170489011827950367ULL, 11711138839819751350ULL, 11684134278103638564ULL, 12130007723450840053ULL, 6932870882017454451ULL, 9801681019644843320ULL, 11679699285816851404ULL, 8806419991805368126ULL, 12512899800201157310ULL, 11274427264690058821ULL, 12557970567579638318ULL, 12080606463368182500ULL, 12247257153199510659ULL, 6473659981986279047ULL, 12368889492875796339ULL, 12031137167199359113ULL, 12080694457320964467ULL, 10396365938878827517ULL, 12098744388323272648ULL, 11202545901009333769ULL, 10981887406166138175ULL, 10612610172116016374ULL, 12319492414911480198ULL, 11675495700979175386ULL, 11463844600166269234ULL, 10500092410606880496ULL, 8095188389446241890ULL, 12387137063476118672ULL, 12017860172601760273ULL, 10693820210283087577ULL, 11626083710969630226ULL, 11067655784823865847ULL, 12234106565923424172ULL, 12621434661585771296ULL, 11536085729331679980ULL, 9644592514148181046ULL, 11067748675215845017ULL, 11337983382320076815ULL, 10874131400943640795ULL, 11441603785153451896ULL, 12531493777194697867ULL, 11851469166874224344ULL, 9640220734581471030ULL, 10779650476525235338ULL, 11608331895792861125ULL, 12333430575383326689ULL, 12576644146737825252ULL, 12144317826020120804ULL, 12482107093757219342ULL, 12621738030205923506ULL, 11635469112269753935ULL, 8982868384806478498ULL, 12054342836473694137ULL, 11608506032050142732ULL, 8969416262126137488ULL, 11923797282569042132ULL, 8658707270930211619ULL, 12311146340393939613ULL, 11986906992495945060ULL, 11270854530768484539ULL, 10825018100580756787ULL, 11721254413393070807ULL, 11631202462001407324ULL, 7280745317454340178ULL, 11225918741008135000ULL, 11928500487487303256ULL, 10446836469472034239ULL, 9843374433722789562ULL, 12113209015313625977ULL, 10946797136447809396ULL, 10928803217938240429ULL, 11937630069996057342ULL, 11680945482440226405ULL, 10726203008470387026ULL, 12599721156469003770ULL, 12401583532008753584ULL, 11658510408920422713ULL, 10568660170960913706ULL, 12491718140301631046ULL, 11694601991453362659ULL, 11568522243979937353ULL, 12667421652202188574ULL, 9384318680198529490ULL, 12667464022261735942ULL, 11568606984409652744ULL, 12149592665238909756ULL, 9303339087467729564ULL, 11856901520899073323ULL, 11190390278903025786ULL, 10460828700423944994ULL, 10559929511839256907ULL, 12136211059648809266ULL, 8191079523077777333ULL, 12253348182906488026ULL, 8434317553931620457ULL, 12420025138444834420ULL, 12145327534881227769ULL, 11744529201328008051ULL, 11649975702174271867ULL, 10762788728503585128ULL, 11627502069942684145ULL, 10654746823640130006ULL, 9434293658220995719ULL, 6912300261044315859ULL, 12068944289251034007ULL, 11100692885115199605ULL, 11253837849241006725ULL, 11695213250730427156ULL, 10582846842154890336ULL, 11650222714770949719ULL, 12046562304619944798ULL, 12514959550385323286ULL, 11830435353590079784ULL, 11749393569076932113ULL, 9484106027672223734ULL, 12285368129611591029ULL, 10583030666902326403ULL, 12069241803263293247ULL, 11582876365898420441ULL, 10704697824185731694ULL, 11654980794590324720ULL, 10506586402217035024ULL, 11371301107027499559ULL, 11992821495881941289ULL, 10641765312043399831ULL, 12456739730515391091ULL, 11087669276879766848ULL, 11506527939928278264ULL, 11614638293481471507ULL, 12605454238968200328ULL, 9750196167825592536ULL, 12456883701807240467ULL, 7129149566058721777ULL, 8408196149339104217ULL } };

static double caret_f64_i64_f1365eec(double x, int64_t n);
static double pow_body_f64_i64_f1365eec(double x, int64_t n);
static double sqrt_f64(double x);
static double clamp_f64_f64_f64(double x, double lo, double hi);
static double exp_f64(double x);

/* function ^(x::Float64, n::Int64) at special/pow.jl:58 */
static double caret_f64_i64_f1365eec(double x, int64_t n) {
double ssa_3;
(void)n;
/* SSA %1 in ^ */

/* SSA %2 in ^ */

/* SSA %3 in ^ */
ssa_3 = pow_body_f64_i64_f1365eec(x, 2LL);

/* SSA %4 in ^ */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return ssa_3;
}

/* function pow_body(x::Float64, n::Int64) at special/pow.jl:118 */
static double pow_body_f64_i64_f1365eec(double x, int64_t n) {
double arg_1;
double arg_2;
double arg_3;
double arg_4;
int64_t arg_5;
double arg_6;
double arg_7;
double arg_8;
double arg_9;
int64_t arg_10;
bool ssa_8;
bool while_cond;
int64_t ssa_10;
bool ssa_11;
NTuple2_f64 ssa_47;
double ssa_13;
double ssa_14;
double ssa_15;
double ssa_16;
double ssa_17;
double ssa_18;
double ssa_19;
double ssa_20;
double ssa_21;
double ssa_22;
double ssa_23;
double ssa_24;
double ssa_25;
double ssa_26;
int64_t ssa_27;
Tuple_f64_f64_f64_f64_i64 ssa_49;
double ssa_3;
double ssa_4;
double ssa_5;
double ssa_6;
int64_t ssa_7;
double ssa_29;
double ssa_30;
double ssa_31;
bool ssa_32;
bool ssa_33;
bool ssa_34;
double ssa_35;
bool ssa_36;
bool ssa_37;
bool ssa_38;
bool ssa_39;
bool ssa_40;
bool ssa_41;
bool ssa_42;
double ssa_43;
double ssa_44;
double ssa_45;
(void)n;
/* SSA %1 in pow_body */

/* SSA %2 in pow_body */

/* SSA %49 in pow_body */
arg_1 = 0.0;
arg_2 = -0.0;
arg_3 = 1.0;
arg_4 = x;
arg_5 = 2LL;
while (1) {

/* SSA %8 in pow_body */
ssa_8 = ((1LL) < (arg_5));

/* SSA %49 in pow_body */
while_cond = ssa_8;
arg_6 = arg_1;
arg_7 = arg_2;
arg_8 = arg_3;
arg_9 = arg_4;
arg_10 = arg_5;
if (!while_cond) { break; }

/* SSA %10 in pow_body */
ssa_10 = ((arg_10) & (1LL));

/* SSA %11 in pow_body */
ssa_11 = ((0LL) < (ssa_10));

/* SSA %47 in pow_body */
if (ssa_11) {

/* SSA %13 in pow_body */
ssa_13 = ((arg_9) * (arg_6));

/* SSA %14 in pow_body */
ssa_14 = fma(arg_8, arg_7, ssa_13);

/* SSA %15 in pow_body */
ssa_15 = ((arg_9) * (arg_8));

/* SSA %16 in pow_body */
ssa_16 = (-(ssa_15));

/* SSA %17 in pow_body */
ssa_17 = fma(arg_9, arg_8, ssa_16);

/* SSA %18 in pow_body */
ssa_18 = ((ssa_17) + (ssa_14));

/* SSA %47 in pow_body */
ssa_47 = (NTuple2_f64){ .elements = { ssa_18, ssa_15 } };
} else {
ssa_47 = (NTuple2_f64){ .elements = { arg_6, arg_8 } };
}

/* SSA %19 in pow_body */
ssa_19 = ssa_47.elements[0];

/* SSA %20 in pow_body */
ssa_20 = ssa_47.elements[1];

/* SSA %21 in pow_body */
ssa_21 = ((arg_9) * (2.0));

/* SSA %22 in pow_body */
ssa_22 = ((ssa_21) * (arg_7));

/* SSA %23 in pow_body */
ssa_23 = ((arg_9) * (arg_9));

/* SSA %24 in pow_body */
ssa_24 = (-(ssa_23));

/* SSA %25 in pow_body */
ssa_25 = fma(arg_9, arg_9, ssa_24);

/* SSA %26 in pow_body */
ssa_26 = ((ssa_25) + (ssa_22));

/* SSA %27 in pow_body */
uint64_t bitcast_src1;
bitcast_src1 = ((((uint64_t)(arg_10))) >> (1ULL));
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_27, &bitcast_src1, sizeof(ssa_27));

/* SSA %49 in pow_body */
arg_1 = ssa_19;
arg_2 = ssa_26;
arg_3 = ssa_20;
arg_4 = ssa_23;
arg_5 = ssa_27;
}
ssa_49 = (Tuple_f64_f64_f64_f64_i64){ .f1 = arg_1, .f2 = arg_2, .f3 = arg_3, .f4 = arg_4, .f5 = arg_5 };

/* SSA %3 in pow_body */
ssa_3 = ssa_49.f1;

/* SSA %4 in pow_body */
ssa_4 = ssa_49.f2;

/* SSA %5 in pow_body */
ssa_5 = ssa_49.f3;

/* SSA %6 in pow_body */
ssa_6 = ssa_49.f4;

/* SSA %7 in pow_body */
ssa_7 = ssa_49.f5;

/* SSA %29 in pow_body */
ssa_29 = ((ssa_6) * (ssa_3));

/* SSA %30 in pow_body */
ssa_30 = fma(ssa_5, ssa_4, ssa_29);

/* SSA %31 in pow_body */
ssa_31 = ((ssa_6) - (ssa_6));

/* SSA %32 in pow_body */
ssa_32 = ((ssa_31) == (ssa_31));

/* SSA %33 in pow_body */
ssa_33 = (!(ssa_32));

/* SSA %34 in pow_body */
ssa_34 = (!(ssa_33));

/* SSA %35 in pow_body */
ssa_35 = ((ssa_30) - (ssa_30));

/* SSA %36 in pow_body */
ssa_36 = ((ssa_35) == (ssa_35));

/* SSA %37 in pow_body */
ssa_37 = (!(ssa_36));

/* SSA %38 in pow_body */
ssa_38 = (!(ssa_37));

/* SSA %39 in pow_body */
ssa_39 = ((ssa_34) & (ssa_38));

/* SSA %40 in pow_body */
ssa_40 = ((ssa_30) == (0.0));

/* SSA %41 in pow_body */
ssa_41 = (!(ssa_40));

/* SSA %42 in pow_body */
ssa_42 = ((ssa_39) & (ssa_41));

/* SSA %43 in pow_body */
ssa_43 = fma(ssa_6, ssa_5, ssa_30);

/* SSA %44 in pow_body */
ssa_44 = ((ssa_6) * (ssa_5));

/* SSA %45 in pow_body */
ssa_45 = ((ssa_42) ? (ssa_43) : (ssa_44));

/* SSA %46 in pow_body */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return ssa_45;
}

/* function sqrt(x::Float64) at math.jl:644 */
static double sqrt_f64(double x) {
bool ssa_1;
double ssa_5;
/* SSA %1 in sqrt */
ssa_1 = ((x) < (0.0));

/* SSA %7 in sqrt */
if (ssa_1) {

/* SSA %3 in sqrt */
synch_fatal("DomainError in throw_complex_domainerror");

/* SSA %4 in sqrt */
synch_fatal("entered unreachable code");
} else {

/* SSA %5 in sqrt */
ssa_5 = sqrt(x);

/* SSA %6 in sqrt */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return ssa_5;
}
}

/* function clamp(x::Float64, lo::Float64, hi::Float64) at intfuncs.jl:1403 */
static double clamp_f64_f64_f64(double x, double lo, double hi) {
bool ssa_1;
bool ssa_4;
/* SSA %1 in clamp */
ssa_1 = ((hi) < (x));

/* SSA %9 in clamp */
if (ssa_1) {

/* SSA %3 in clamp */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return hi;
} else {

/* SSA %4 in clamp */
ssa_4 = ((x) < (lo));

/* SSA %8 in clamp */
if (ssa_4) {

/* SSA %6 in clamp */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return lo;
} else {

/* SSA %7 in clamp */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return x;
}
}
}

/* function exp(x::Float64) at special/exp.jl:329 */
static double exp_f64(double x) {
double ssa_1;
uint64_t ssa_2;
int32_t ssa_3;
double ssa_4;
double ssa_5;
double ssa_6;
int32_t ssa_7;
int64_t ssa_8;
int64_t ssa_9;
int64_t ssa_10;
uint64_t ssa_11;
uint64_t ssa_12;
uint64_t ssa_13;
double ssa_14;
uint64_t ssa_15;
uint64_t ssa_16;
double ssa_17;
double ssa_18;
double ssa_19;
double ssa_20;
double ssa_21;
double ssa_22;
double ssa_23;
double ssa_24;
bool ssa_25;
bool ssa_26;
Tuple_f64_i64 ssa_72;
bool ssa_28;
bool ssa_29;
Tuple_f64_i64 ssa_69;
bool ssa_32;
Tuple_f64_i64 ssa_66;
bool ssa_35;
Tuple_f64_i64 ssa_63;
int64_t ssa_38;
bool ssa_39;
Tuple_f64_i64 ssa_60;
uint64_t ssa_41;
uint64_t ssa_42;
uint64_t ssa_43;
uint64_t ssa_44;
uint64_t ssa_45;
double ssa_46;
double ssa_47;
double ssa_61;
int64_t ssa_62;
double ssa_64;
int64_t ssa_65;
double ssa_67;
int64_t ssa_68;
double ssa_70;
int64_t ssa_71;
double ssa_57;
int64_t ssa_58;
bool ssa_59;
NTuple1_f64 ssa_73;
int64_t ssa_49;
int64_t ssa_50;
int64_t ssa_51;
int64_t ssa_52;
double ssa_53;
double ssa_55;
/* SSA %1 in exp */
ssa_1 = fma(x, 369.3299304675746, 6.755399441055744e15);

/* SSA %2 in exp */
double bitcast_src1;
bitcast_src1 = ssa_1;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_2, &bitcast_src1, sizeof(ssa_2));

/* SSA %3 in exp */
uint32_t bitcast_src2;
bitcast_src2 = ((uint32_t)(ssa_2));
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_3, &bitcast_src2, sizeof(ssa_3));

/* SSA %4 in exp */
ssa_4 = ((ssa_1) - (6.755399441055744e15));

/* SSA %5 in exp */
ssa_5 = fma(ssa_4, -0.002707606173999011, x);

/* SSA %6 in exp */
ssa_6 = fma(ssa_4, -6.327543041662719e-14, ssa_5);

/* SSA %7 in exp */
uint32_t bitcast_src3;
bitcast_src3 = ((uint32_t)(((((((int64_t)(ssa_3))) < (0LL))) ? ((~((((~(((uint64_t)(((int64_t)(ssa_3))))))) >> (8ULL))))) : (((((uint64_t)(((int64_t)(ssa_3))))) >> (8ULL))))));
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_7, &bitcast_src3, sizeof(ssa_7));

/* SSA %8 in exp */
ssa_8 = ((int64_t)(ssa_3));

/* SSA %9 in exp */
ssa_9 = ((ssa_8) & (255LL));

/* SSA %10 in exp */
uint64_t bitcast_src4;
bitcast_src4 = ((((uint64_t)(ssa_9))) + (((uint64_t)(1LL))));
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_10, &bitcast_src4, sizeof(ssa_10));

/* SSA %11 in exp */
ssa_11 = global_Math_J_TABLE.elements[(ssa_10) - 1];

/* SSA %12 in exp */
ssa_12 = ((ssa_11) & (global_Math_JU_MASK));

/* SSA %13 in exp */
ssa_13 = ((global_Math_JU_CONST) | (ssa_12));

/* SSA %14 in exp */
uint64_t bitcast_src5;
bitcast_src5 = ssa_13;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_14, &bitcast_src5, sizeof(ssa_14));

/* SSA %15 in exp */
ssa_15 = ((ssa_11) >> (8ULL));

/* SSA %16 in exp */
ssa_16 = ((global_Math_JL_CONST) | (ssa_15));

/* SSA %17 in exp */
uint64_t bitcast_src6;
bitcast_src6 = ssa_16;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_17, &bitcast_src6, sizeof(ssa_17));

/* SSA %18 in exp */
ssa_18 = fma(ssa_6, 0.04166666857598777, 0.1666666857598779);

/* SSA %19 in exp */
ssa_19 = fma(ssa_6, ssa_18, 0.4999999999999997);

/* SSA %20 in exp */
ssa_20 = fma(ssa_6, ssa_19, 0.9999999999999912);

/* SSA %21 in exp */
ssa_21 = ((ssa_6) * (ssa_20));

/* SSA %22 in exp */
ssa_22 = fma(ssa_14, ssa_21, ssa_17);

/* SSA %23 in exp */
ssa_23 = ((ssa_22) + (ssa_14));

/* SSA %24 in exp */
ssa_24 = fabs(x);

/* SSA %25 in exp */
ssa_25 = ((ssa_24) <= (708.3964185322641));

/* SSA %26 in exp */
ssa_26 = (!(ssa_25));

/* SSA %72 in exp */
if (ssa_26) {

/* SSA %28 in exp */
ssa_28 = ((x) == (x));

/* SSA %29 in exp */
ssa_29 = (!(ssa_28));

/* SSA %69 in exp */
if (ssa_29) {
ssa_69 = (Tuple_f64_i64){ .f1 = x, .f2 = 1LL };
} else {

/* SSA %32 in exp */
ssa_32 = ((709.7827128933841) <= (x));

/* SSA %66 in exp */
if (ssa_32) {
ssa_66 = (Tuple_f64_i64){ .f1 = global_Math_Inf, .f2 = 1LL };
} else {

/* SSA %35 in exp */
ssa_35 = ((x) <= (-745.1332191019412));

/* SSA %63 in exp */
if (ssa_35) {
ssa_63 = (Tuple_f64_i64){ .f1 = 0.0, .f2 = 1LL };
} else {

/* SSA %38 in exp */
ssa_38 = ((int64_t)(ssa_7));

/* SSA %39 in exp */
ssa_39 = ((ssa_38) <= (-53LL));

/* SSA %60 in exp */
if (ssa_39) {

/* SSA %41 in exp */
ssa_41 = ((uint64_t)(ssa_7));

/* SSA %42 in exp */
ssa_42 = ((ssa_41) + (53ULL));

/* SSA %43 in exp */
ssa_43 = ((ssa_42) << (52ULL));

/* SSA %44 in exp */
double bitcast_src7;
bitcast_src7 = ssa_23;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_44, &bitcast_src7, sizeof(ssa_44));

/* SSA %45 in exp */
ssa_45 = ((ssa_43) + (ssa_44));

/* SSA %46 in exp */
uint64_t bitcast_src8;
bitcast_src8 = ssa_45;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_46, &bitcast_src8, sizeof(ssa_46));

/* SSA %47 in exp */
ssa_47 = ((ssa_46) * (1.1102230246251565e-16));

/* SSA %60 in exp */
ssa_60 = (Tuple_f64_i64){ .f1 = ssa_47, .f2 = 1LL };
} else {
ssa_60 = (Tuple_f64_i64){ .f1 = 0.0, .f2 = 0LL };
}

/* SSA %61 in exp */
ssa_61 = ssa_60.f1;

/* SSA %62 in exp */
ssa_62 = ssa_60.f2;

/* SSA %63 in exp */
ssa_63 = (Tuple_f64_i64){ .f1 = ssa_61, .f2 = ssa_62 };
}

/* SSA %64 in exp */
ssa_64 = ssa_63.f1;

/* SSA %65 in exp */
ssa_65 = ssa_63.f2;

/* SSA %66 in exp */
ssa_66 = (Tuple_f64_i64){ .f1 = ssa_64, .f2 = ssa_65 };
}

/* SSA %67 in exp */
ssa_67 = ssa_66.f1;

/* SSA %68 in exp */
ssa_68 = ssa_66.f2;

/* SSA %69 in exp */
ssa_69 = (Tuple_f64_i64){ .f1 = ssa_67, .f2 = ssa_68 };
}

/* SSA %70 in exp */
ssa_70 = ssa_69.f1;

/* SSA %71 in exp */
ssa_71 = ssa_69.f2;

/* SSA %72 in exp */
ssa_72 = (Tuple_f64_i64){ .f1 = ssa_70, .f2 = ssa_71 };
} else {
ssa_72 = (Tuple_f64_i64){ .f1 = 0.0, .f2 = 0LL };
}

/* SSA %57 in exp */
ssa_57 = ssa_72.f1;

/* SSA %58 in exp */
ssa_58 = ssa_72.f2;

/* SSA %59 in exp */
ssa_59 = ((ssa_58) == (0LL));

/* SSA %73 in exp */
if (ssa_59) {

/* SSA %49 in exp */
ssa_49 = ((int64_t)(ssa_7));

/* SSA %50 in exp */
uint64_t bitcast_src9;
bitcast_src9 = ((((uint64_t)(ssa_49))) << (52ULL));
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_50, &bitcast_src9, sizeof(ssa_50));

/* SSA %51 in exp */
double bitcast_src10;
bitcast_src10 = ssa_23;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_51, &bitcast_src10, sizeof(ssa_51));

/* SSA %52 in exp */
uint64_t bitcast_src11;
bitcast_src11 = ((((uint64_t)(ssa_50))) + (((uint64_t)(ssa_51))));
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_52, &bitcast_src11, sizeof(ssa_52));

/* SSA %53 in exp */
int64_t bitcast_src12;
bitcast_src12 = ssa_52;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&ssa_53, &bitcast_src12, sizeof(ssa_53));

/* SSA %73 in exp */
ssa_73 = (NTuple1_f64){ .elements = { ssa_53 } };
} else {
ssa_73 = (NTuple1_f64){ .elements = { ssa_57 } };
}

/* SSA %55 in exp */
ssa_55 = ssa_73.elements[0];

/* SSA %56 in exp */
// cppcheck-suppress misra-c2012-15.5 ; structured Julia control flow
return ssa_55;
}

/* @node top(x_ref::Float64, x::Float64, w::Float64, v_dc::Float64, clock1::Bool, config::SynchToolkit.SynchRuntime.Config) at SynchToolkit/FUnNU/src/runtime_compiled.jl:76 */
// cppcheck-suppress-begin misra-c2012-8.7 ; exported entry point
actuator_controller_out actuator_controller_step(double x_ref, double x, double w, double v_dc, bool clock1, Config * config, actuator_controller_mem* self) {
double speed_pi_I_u28_t_u29_4;
bool first_tick_7;
double voltage_filter_v_f_u28_t_u29_5;
bool first_tick_8;
double speed_pi_eI_u28_t_u29_6;
bool first_tick_9;
double position_loop_x_u28_t_u29;
double position_loop_x_ref_u28_t_u29;
double position_loop_w_ref_u28_t_u29;
double speed_pi_u_s_u28_t_u29;
double speed_pi_u_m_u28_t_u29;
double speed_pi_e_u28_t_u29;
double speed_pi_uff_u28_t_u29;
double voltage_filter_u_u28_t_u29;
double weakening_w_u28_t_u29;
double weakening_w_e_u28_t_u29;
double weakening_ca_u28_t_u29;
double weakening_cb_u28_t_u29;
double weakening_c_max_u28_t_u29;
double weakening_qa_u28_t_u29;
double weakening_qb_u28_t_u29;
double anon_1;
double speed_pi_I_u28_t_u29_SYNshiftn1;
double anon_2;
double voltage_filter_v_f_u28_t_u29_SYNshiftn1;
double voltage_filter_v_f_u28_t_u29;
double voltage_filter_y_u28_t_u29;
double weakening_v_dc_u28_t_u29;
double weakening_v_plan_u28_t_u29;
double weakening_cc_u28_t_u29;
int64_t anon_3;
double speed_pi_eI_u28_t_u29_SYNshiftn1;
double speed_pi_I_u28_t_u29;
double speed_pi_v_u28_t_u29;
double speed_pi_y_u28_t_u29;
double speed_pi_ut_u28_t_u29;
double speed_pi_eI_u28_t_u29;
double weakening_i_q_in_u28_t_u29;
double weakening_i_q_lim_u28_t_u29;
double weakening_i_d_circle_u28_t_u29;
double weakening_qc_u28_t_u29;
double weakening_disc_u28_t_u29;
double weakening_i_d_fw_u28_t_u29;
double weakening_i_d_ref_u28_t_u29;
double weakening_i_q_ref_u28_t_u29;
double i_d_ref = 0.0;
double i_q_ref = 0.0;
/* equation speed_pi₊I(t)@4 = pre(speed_pi₊I(t)) */
speed_pi_I_u28_t_u29_4 = self->speed_pi_I_u28_t_u29;

/* equation first_tick@7 = pre(false; init=true) */
first_tick_7 = self->first_tick_7;

/* equation voltage_filter₊v_f(t)@5 = pre(voltage_filter₊v_f(t)) */
voltage_filter_v_f_u28_t_u29_5 = self->voltage_filter_v_f_u28_t_u29;

/* equation first_tick@8 = pre(false; init=true) */
first_tick_8 = self->first_tick_8;

/* equation speed_pi₊eI(t)@6 = pre(speed_pi₊eI(t)) */
speed_pi_eI_u28_t_u29_6 = self->speed_pi_eI_u28_t_u29;

/* equation first_tick@9 = pre(false; init=true) */
first_tick_9 = self->first_tick_9;

/* equation position_loop₊x(t) = x */
if (clock1) {
position_loop_x_u28_t_u29 = x;

/* equation position_loop₊x_ref(t) = x_ref */
position_loop_x_ref_u28_t_u29 = x_ref;

/* equation position_loop₊w_ref(t) = *(min(max(*(+(*(-1, position_loop₊x(t)), position_loop₊x_ref(t)), getfield(when(config, clock1), :w_pos)), *(-1, getfield(when(config, clock1), :v_max))), getfield(when(config, clock1), :v_max)), getfield(when(config, clock1), :k_screw)) */
double bitcast_src1;
bitcast_src1 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast2;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast2, &bitcast_src1, sizeof(bitcast2));
double bitcast_src3;
bitcast_src3 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast4;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast4, &bitcast_src3, sizeof(bitcast4));
double bitcast_src5;
bitcast_src5 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast6;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast6, &bitcast_src5, sizeof(bitcast6));
double bitcast_src7;
bitcast_src7 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast8;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast8, &bitcast_src7, sizeof(bitcast8));
double bitcast_src9;
bitcast_src9 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast10;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast10, &bitcast_src9, sizeof(bitcast10));
double bitcast_src11;
bitcast_src11 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast12;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast12, &bitcast_src11, sizeof(bitcast12));
double bitcast_src13;
double bitcast_src14;
bitcast_src14 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast15;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast15, &bitcast_src14, sizeof(bitcast15));
bitcast_src13 = ((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast15) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))));
uint64_t bitcast16;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast16, &bitcast_src13, sizeof(bitcast16));
double bitcast_src17;
bitcast_src17 = ((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos));
uint64_t bitcast18;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast18, &bitcast_src17, sizeof(bitcast18));
position_loop_w_ref_u28_t_u29 = ((((((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast2) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))))) != (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast4) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))))))) ? (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast6) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))))) : (((((config->v_max) != (config->v_max))) ? (config->v_max) : (((((((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast8) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))))) < (config->v_max))) ? (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast10) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))))) : (((((config->v_max) < (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast12) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))))))) ? (config->v_max) : (((((((bitcast16) & (9223372036854775808ULL))) != (0ULL))) ? (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) != (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((-1.0) * (config->v_max))) != (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) < (((-1.0) * (config->v_max))))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (config->v_max))) < (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))) ? (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))) : (((((((bitcast18) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->v_max))) : (((((((-1.0) * (position_loop_x_u28_t_u29))) + (position_loop_x_ref_u28_t_u29))) * (config->w_pos))))))))))))) : (config->v_max))))))))))) * (config->k_screw));

/* equation speed_pi₊u_s(t) = position_loop₊w_ref(t) */
speed_pi_u_s_u28_t_u29 = position_loop_w_ref_u28_t_u29;

/* equation speed_pi₊u_m(t) = w */
speed_pi_u_m_u28_t_u29 = w;

/* equation speed_pi₊e(t) = +(speed_pi₊u_s(t), *(-1, speed_pi₊u_m(t))) */
speed_pi_e_u28_t_u29 = ((speed_pi_u_s_u28_t_u29) + (((-1.0) * (speed_pi_u_m_u28_t_u29))));

/* equation speed_pi₊uff(t) = 0.0 */
speed_pi_uff_u28_t_u29 = 0.0;

/* equation voltage_filter₊u(t) = v_dc */
voltage_filter_u_u28_t_u29 = v_dc;

/* equation weakening₊w(t) = w */
weakening_w_u28_t_u29 = w;

/* equation weakening₊w_e(t) = *(weakening₊w(t), getfield(when(config, clock1), :p)) */
weakening_w_e_u28_t_u29 = ((weakening_w_u28_t_u29) * (config->p));

/* equation weakening₊ca(t) = *(getfield(when(config, clock1), :Ls), getfield(when(config, clock1), :psi_m), ^(weakening₊w_e(t), 2)) */
weakening_ca_u28_t_u29 = ((((config->Ls) * (config->psi_m))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)));

/* equation weakening₊cb(t) = *(getfield(when(config, clock1), :Rs), getfield(when(config, clock1), :psi_m), weakening₊w_e(t)) */
weakening_cb_u28_t_u29 = ((((config->Rs) * (config->psi_m))) * (weakening_w_e_u28_t_u29));

/* equation weakening₊c_max(t) = *(sqrt(+(1.0e-12, ^(weakening₊ca(t), 2), ^(weakening₊cb(t), 2))), getfield(when(config, clock1), :i_max)) */
weakening_c_max_u28_t_u29 = ((sqrt_f64(((((1.0e-12) + (caret_f64_i64_f1365eec(weakening_ca_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_cb_u28_t_u29, 2LL))))) * (config->i_max));

/* equation weakening₊qa(t) = +(*(^(getfield(when(config, clock1), :Ls), 2), ^(weakening₊w_e(t), 2)), ^(getfield(when(config, clock1), :Rs), 2)) */
weakening_qa_u28_t_u29 = ((((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->Rs, 2LL)));

/* equation weakening₊qb(t) = *(getfield(when(config, clock1), :Ls), getfield(when(config, clock1), :psi_m), ^(weakening₊w_e(t), 2)) */
weakening_qb_u28_t_u29 = ((((config->Ls) * (config->psi_m))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)));

/* equation anon@1 = getfield(when(config, clock1), :speed_pi₊initialization__x0) */
anon_1 = config->speed_pi_initialization_x0;

/* equation speed_pi₊I(t)SYNshiftn1 = if first_tick@7 then anon@1 else speed_pi₊I(t)@4 */
speed_pi_I_u28_t_u29_SYNshiftn1 = ((first_tick_7) ? (anon_1) : (speed_pi_I_u28_t_u29_4));

/* equation anon@2 = getfield(when(config, clock1), :voltage_filter₊V0) */
anon_2 = config->voltage_filter_V0;

/* equation voltage_filter₊v_f(t)SYNshiftn1 = if first_tick@8 then anon@2 else voltage_filter₊v_f(t)@5 */
voltage_filter_v_f_u28_t_u29_SYNshiftn1 = ((first_tick_8) ? (anon_2) : (voltage_filter_v_f_u28_t_u29_5));

/* equation voltage_filter₊v_f(t) = +(*(+(voltage_filter₊u(t), *(-1, voltage_filter₊v_f(t)SYNshiftn1)), +(1, *(-1, exp(*(-1, getfield(when(config, clock1), :w_weakening), 0.00025))))), voltage_filter₊v_f(t)SYNshiftn1) */
voltage_filter_v_f_u28_t_u29 = ((((((voltage_filter_u_u28_t_u29) + (((-1.0) * (voltage_filter_v_f_u28_t_u29_SYNshiftn1))))) * (((1.0) + (((-1.0) * (exp_f64(((((-1.0) * (config->w_weakening))) * (0.00025)))))))))) + (voltage_filter_v_f_u28_t_u29_SYNshiftn1));

/* equation voltage_filter₊y(t) = voltage_filter₊v_f(t) */
voltage_filter_y_u28_t_u29 = voltage_filter_v_f_u28_t_u29;

/* equation weakening₊v_dc(t) = voltage_filter₊y(t) */
weakening_v_dc_u28_t_u29 = voltage_filter_y_u28_t_u29;

/* equation weakening₊v_plan(t) = *(0.5773502691896258, weakening₊v_dc(t), getfield(when(config, clock1), :m_max), getfield(when(config, clock1), :weakening₊k_v)) */
weakening_v_plan_u28_t_u29 = ((((((0.5773502691896258) * (weakening_v_dc_u28_t_u29))) * (config->m_max))) * (config->weakening_k_v));

/* equation weakening₊cc(t) = min(max(/(+(^(weakening₊v_plan(t), 2), *(-1, +(^(getfield(when(config, clock1), :psi_m), 2), *(^(getfield(when(config, clock1), :Ls), 2), ^(getfield(when(config, clock1), :i_max), 2))), ^(weakening₊w_e(t), 2)), *(-1, ^(getfield(when(config, clock1), :Rs), 2), ^(getfield(when(config, clock1), :i_max), 2))), 2), *(-1, weakening₊c_max(t))), weakening₊c_max(t)) */
double bitcast_src19;
bitcast_src19 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast20;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast20, &bitcast_src19, sizeof(bitcast20));
double bitcast_src21;
bitcast_src21 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast22;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast22, &bitcast_src21, sizeof(bitcast22));
double bitcast_src23;
bitcast_src23 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast24;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast24, &bitcast_src23, sizeof(bitcast24));
double bitcast_src25;
bitcast_src25 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast26;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast26, &bitcast_src25, sizeof(bitcast26));
double bitcast_src27;
bitcast_src27 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast28;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast28, &bitcast_src27, sizeof(bitcast28));
double bitcast_src29;
bitcast_src29 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast30;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast30, &bitcast_src29, sizeof(bitcast30));
double bitcast_src31;
double bitcast_src32;
bitcast_src32 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast33;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast33, &bitcast_src32, sizeof(bitcast33));
bitcast_src31 = ((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast33) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))));
uint64_t bitcast34;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast34, &bitcast_src31, sizeof(bitcast34));
double bitcast_src35;
bitcast_src35 = ((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0));
uint64_t bitcast36;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast36, &bitcast_src35, sizeof(bitcast36));
weakening_cc_u28_t_u29 = ((((((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast20) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) != (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast22) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))))) ? (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast24) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) : (((((weakening_c_max_u28_t_u29) != (weakening_c_max_u28_t_u29))) ? (weakening_c_max_u28_t_u29) : (((((((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast26) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) < (weakening_c_max_u28_t_u29))) ? (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast28) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) : (((((weakening_c_max_u28_t_u29) < (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast30) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))))) ? (weakening_c_max_u28_t_u29) : (((((((bitcast34) & (9223372036854775808ULL))) != (0ULL))) ? (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) != (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) != (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) < (((-1.0) * (weakening_c_max_u28_t_u29))))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((-1.0) * (weakening_c_max_u28_t_u29))) < (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))) ? (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))) : (((((((bitcast36) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (weakening_c_max_u28_t_u29))) : (((((((caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)) + (((((-1.0) * (((caret_f64_i64_f1365eec(config->psi_m, 2LL)) + (((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))))) + (((((-1.0) * (caret_f64_i64_f1365eec(config->Rs, 2LL)))) * (caret_f64_i64_f1365eec(config->i_max, 2LL)))))) / (2.0))))))))))))) : (weakening_c_max_u28_t_u29))))))))));

/* equation anon@3 = 0 */
anon_3 = 0LL;

/* equation speed_pi₊eI(t)SYNshiftn1 = if first_tick@9 then Float64(anon@3) else speed_pi₊eI(t)@6 */
speed_pi_eI_u28_t_u29_SYNshiftn1 = ((first_tick_9) ? (((double)(anon_3))) : (speed_pi_eI_u28_t_u29_6));

/* equation speed_pi₊I(t) = +(speed_pi₊I(t)SYNshiftn1, *(speed_pi₊eI(t)SYNshiftn1, /(*(1/ /4, getfield(when(config, clock1), :J_total), ^(getfield(when(config, clock1), :w_speed), 2)), *(1.5, getfield(when(config, clock1), :p), getfield(when(config, clock1), :psi_m))), 0.00025)) */
speed_pi_I_u28_t_u29 = ((speed_pi_I_u28_t_u29_SYNshiftn1) + (((((speed_pi_eI_u28_t_u29_SYNshiftn1) * (((((((0.25) * (config->J_total))) * (caret_f64_i64_f1365eec(config->w_speed, 2LL)))) / (((((1.5) * (config->p))) * (config->psi_m))))))) * (0.00025))));

/* equation speed_pi₊v(t) = +(speed_pi₊uff(t), *(/(*(getfield(when(config, clock1), :J_total), getfield(when(config, clock1), :w_speed)), *(1.5, getfield(when(config, clock1), :p), getfield(when(config, clock1), :psi_m))), +(*(speed_pi₊u_s(t), getfield(when(config, clock1), :speed_pi₊wp)), *(-1, speed_pi₊u_m(t)))), speed_pi₊I(t)) */
speed_pi_v_u28_t_u29 = ((((speed_pi_uff_u28_t_u29) + (((((((config->J_total) * (config->w_speed))) / (((((1.5) * (config->p))) * (config->psi_m))))) * (((((speed_pi_u_s_u28_t_u29) * (config->speed_pi_wp))) + (((-1.0) * (speed_pi_u_m_u28_t_u29))))))))) + (speed_pi_I_u28_t_u29));

/* equation speed_pi₊y(t) = clamp(speed_pi₊v(t), if <(0, getfield(when(config, clock1), :i_max)) then *(-1, getfield(when(config, clock1), :i_max)) else -Inf, getfield(when(config, clock1), :i_max)) */
speed_pi_y_u28_t_u29 = clamp_f64_f64_f64(speed_pi_v_u28_t_u29, ((((((0.0) < (config->i_max))) | (false))) ? (((-1.0) * (config->i_max))) : ((-INFINITY))), config->i_max);

/* equation speed_pi₊ut(t) = speed_pi₊y(t) */
speed_pi_ut_u28_t_u29 = speed_pi_y_u28_t_u29;

/* equation speed_pi₊eI(t) = +(/(+(*(-1, speed_pi₊v(t)), speed_pi₊ut(t)), *(/(*(getfield(when(config, clock1), :J_total), getfield(when(config, clock1), :w_speed)), *(1.5, getfield(when(config, clock1), :p), getfield(when(config, clock1), :psi_m))), getfield(when(config, clock1), :speed_pi₊Ni))), speed_pi₊e(t)) */
speed_pi_eI_u28_t_u29 = ((((((((-1.0) * (speed_pi_v_u28_t_u29))) + (speed_pi_ut_u28_t_u29))) / (((((((config->J_total) * (config->w_speed))) / (((((1.5) * (config->p))) * (config->psi_m))))) * (config->speed_pi_Ni))))) + (speed_pi_e_u28_t_u29));

/* equation weakening₊i_q_in(t) = speed_pi₊y(t) */
weakening_i_q_in_u28_t_u29 = speed_pi_y_u28_t_u29;

/* equation weakening₊i_q_lim(t) = min(max(weakening₊i_q_in(t), *(-1, getfield(when(config, clock1), :i_max))), getfield(when(config, clock1), :i_max)) */
double bitcast_src37;
bitcast_src37 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast38;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast38, &bitcast_src37, sizeof(bitcast38));
double bitcast_src39;
bitcast_src39 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast40;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast40, &bitcast_src39, sizeof(bitcast40));
double bitcast_src41;
bitcast_src41 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast42;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast42, &bitcast_src41, sizeof(bitcast42));
double bitcast_src43;
bitcast_src43 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast44;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast44, &bitcast_src43, sizeof(bitcast44));
double bitcast_src45;
bitcast_src45 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast46;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast46, &bitcast_src45, sizeof(bitcast46));
double bitcast_src47;
bitcast_src47 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast48;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast48, &bitcast_src47, sizeof(bitcast48));
double bitcast_src49;
double bitcast_src50;
bitcast_src50 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast51;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast51, &bitcast_src50, sizeof(bitcast51));
bitcast_src49 = ((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast51) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))));
uint64_t bitcast52;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast52, &bitcast_src49, sizeof(bitcast52));
double bitcast_src53;
bitcast_src53 = weakening_i_q_in_u28_t_u29;
uint64_t bitcast54;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast54, &bitcast_src53, sizeof(bitcast54));
weakening_i_q_lim_u28_t_u29 = ((((((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast38) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) != (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast40) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))))) ? (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast42) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) : (((((config->i_max) != (config->i_max))) ? (config->i_max) : (((((((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast44) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) < (config->i_max))) ? (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast46) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) : (((((config->i_max) < (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast48) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))))) ? (config->i_max) : (((((((bitcast52) & (9223372036854775808ULL))) != (0ULL))) ? (((((weakening_i_q_in_u28_t_u29) != (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((-1.0) * (config->i_max))) != (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((weakening_i_q_in_u28_t_u29) < (((-1.0) * (config->i_max))))) ? (((-1.0) * (config->i_max))) : (((((((-1.0) * (config->i_max))) < (weakening_i_q_in_u28_t_u29))) ? (weakening_i_q_in_u28_t_u29) : (((((((bitcast54) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (config->i_max))) : (weakening_i_q_in_u28_t_u29))))))))))) : (config->i_max))))))))));

/* equation weakening₊i_d_circle(t) = min(*(^(/(getfield(when(config, clock1), :i_max), weakening₊c_max(t)), 2), +(*(weakening₊cc(t), weakening₊ca(t)), *(-1, sqrt(+(*(-1, ^(weakening₊cc(t), 2)), ^(weakening₊c_max(t), 2))), if <(weakening₊i_q_lim(t), 0) then -1 else 1, weakening₊cb(t)))), 0) */
double bitcast_src55;
bitcast_src55 = ((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))));
uint64_t bitcast56;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast56, &bitcast_src55, sizeof(bitcast56));
weakening_i_d_circle_u28_t_u29 = ((((((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) != (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))))) ? (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) : (((((0.0) != (0.0))) ? (0.0) : (((((((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) < (0.0))) ? (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) : (((((0.0) < (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))))) ? (0.0) : (((((((bitcast56) & (9223372036854775808ULL))) != (0ULL))) ? (((caret_f64_i64_f1365eec(((config->i_max) / (weakening_c_max_u28_t_u29)), 2LL)) * (((((weakening_cc_u28_t_u29) * (weakening_ca_u28_t_u29))) + (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_cc_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(weakening_c_max_u28_t_u29, 2LL))))))) * (((double)(((((((weakening_i_q_lim_u28_t_u29) < (0.0))) | (false))) ? (-1LL) : (1LL))))))) * (weakening_cb_u28_t_u29))))))) : (0.0))))))))));

/* equation weakening₊qc(t) = +(*(-1, ^(weakening₊v_plan(t), 2)), ^(+(*(getfield(when(config, clock1), :psi_m), weakening₊w_e(t)), *(getfield(when(config, clock1), :Rs), weakening₊i_q_lim(t))), 2), *(^(getfield(when(config, clock1), :Ls), 2), ^(weakening₊i_q_lim(t), 2), ^(weakening₊w_e(t), 2))) */
weakening_qc_u28_t_u29 = ((((((-1.0) * (caret_f64_i64_f1365eec(weakening_v_plan_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(((((config->psi_m) * (weakening_w_e_u28_t_u29))) + (((config->Rs) * (weakening_i_q_lim_u28_t_u29)))), 2LL)))) + (((((caret_f64_i64_f1365eec(config->Ls, 2LL)) * (caret_f64_i64_f1365eec(weakening_i_q_lim_u28_t_u29, 2LL)))) * (caret_f64_i64_f1365eec(weakening_w_e_u28_t_u29, 2LL)))));

/* equation weakening₊disc(t) = +(*(-1, weakening₊qa(t), weakening₊qc(t)), ^(weakening₊qb(t), 2)) */
weakening_disc_u28_t_u29 = ((((((-1.0) * (weakening_qa_u28_t_u29))) * (weakening_qc_u28_t_u29))) + (caret_f64_i64_f1365eec(weakening_qb_u28_t_u29, 2LL)));

/* equation weakening₊i_d_fw(t) = min(/(+(*(-1, weakening₊qb(t)), sqrt(max(weakening₊disc(t), 0))), weakening₊qa(t)), 0) */
double bitcast_src57;
bitcast_src57 = weakening_disc_u28_t_u29;
uint64_t bitcast58;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast58, &bitcast_src57, sizeof(bitcast58));
double bitcast_src59;
bitcast_src59 = weakening_disc_u28_t_u29;
uint64_t bitcast60;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast60, &bitcast_src59, sizeof(bitcast60));
double bitcast_src61;
bitcast_src61 = weakening_disc_u28_t_u29;
uint64_t bitcast62;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast62, &bitcast_src61, sizeof(bitcast62));
double bitcast_src63;
bitcast_src63 = weakening_disc_u28_t_u29;
uint64_t bitcast64;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast64, &bitcast_src63, sizeof(bitcast64));
double bitcast_src65;
bitcast_src65 = weakening_disc_u28_t_u29;
uint64_t bitcast66;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast66, &bitcast_src65, sizeof(bitcast66));
double bitcast_src67;
bitcast_src67 = weakening_disc_u28_t_u29;
uint64_t bitcast68;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast68, &bitcast_src67, sizeof(bitcast68));
double bitcast_src69;
double bitcast_src70;
bitcast_src70 = weakening_disc_u28_t_u29;
uint64_t bitcast71;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast71, &bitcast_src70, sizeof(bitcast71));
bitcast_src69 = ((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast71) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29));
uint64_t bitcast72;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast72, &bitcast_src69, sizeof(bitcast72));
double bitcast_src73;
bitcast_src73 = weakening_disc_u28_t_u29;
uint64_t bitcast74;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast74, &bitcast_src73, sizeof(bitcast74));
weakening_i_d_fw_u28_t_u29 = ((((((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast58) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) != (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast60) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))))) ? (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast62) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) : (((((0.0) != (0.0))) ? (0.0) : (((((((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast64) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) < (0.0))) ? (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast66) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) : (((((0.0) < (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast68) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))))) ? (0.0) : (((((((bitcast72) & (9223372036854775808ULL))) != (0ULL))) ? (((((((-1.0) * (weakening_qb_u28_t_u29))) + (sqrt_f64(((((weakening_disc_u28_t_u29) != (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((0.0) != (0.0))) ? (0.0) : (((((weakening_disc_u28_t_u29) < (0.0))) ? (0.0) : (((((0.0) < (weakening_disc_u28_t_u29))) ? (weakening_disc_u28_t_u29) : (((((((bitcast74) & (9223372036854775808ULL))) != (0ULL))) ? (0.0) : (weakening_disc_u28_t_u29)))))))))))))) / (weakening_qa_u28_t_u29))) : (0.0))))))))));

/* equation weakening₊i_d_ref(t) = if getfield(when(config, clock1), :field_weakening) then if <(weakening₊disc(t), 0) then weakening₊i_d_circle(t) else if <(^(getfield(when(config, clock1), :i_max), 2), +(^(weakening₊i_q_lim(t), 2), ^(weakening₊i_d_fw(t), 2))) then weakening₊i_d_circle(t) else weakening₊i_d_fw(t) else 0.0 */
if (config->field_weakening) {
if (((((weakening_disc_u28_t_u29) < (0.0))) | (false))) {
weakening_i_d_ref_u28_t_u29 = weakening_i_d_circle_u28_t_u29;
} else {
if (((caret_f64_i64_f1365eec(config->i_max, 2LL)) < (((caret_f64_i64_f1365eec(weakening_i_q_lim_u28_t_u29, 2LL)) + (caret_f64_i64_f1365eec(weakening_i_d_fw_u28_t_u29, 2LL)))))) {
weakening_i_d_ref_u28_t_u29 = weakening_i_d_circle_u28_t_u29;
} else {
weakening_i_d_ref_u28_t_u29 = weakening_i_d_fw_u28_t_u29;
}
}
} else {
weakening_i_d_ref_u28_t_u29 = 0.0;
}

/* equation i_d_ref = weakening₊i_d_ref(t) */
i_d_ref = weakening_i_d_ref_u28_t_u29;

/* equation weakening₊i_q_ref(t) = min(max(weakening₊i_q_lim(t), *(-1, sqrt(+(*(-1, ^(weakening₊i_d_ref(t), 2)), ^(getfield(when(config, clock1), :i_max), 2))))), sqrt(+(*(-1, ^(weakening₊i_d_ref(t), 2)), ^(getfield(when(config, clock1), :i_max), 2)))) */
double bitcast_src75;
bitcast_src75 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast76;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast76, &bitcast_src75, sizeof(bitcast76));
double bitcast_src77;
bitcast_src77 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast78;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast78, &bitcast_src77, sizeof(bitcast78));
double bitcast_src79;
bitcast_src79 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast80;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast80, &bitcast_src79, sizeof(bitcast80));
double bitcast_src81;
bitcast_src81 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast82;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast82, &bitcast_src81, sizeof(bitcast82));
double bitcast_src83;
bitcast_src83 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast84;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast84, &bitcast_src83, sizeof(bitcast84));
double bitcast_src85;
bitcast_src85 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast86;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast86, &bitcast_src85, sizeof(bitcast86));
double bitcast_src87;
double bitcast_src88;
bitcast_src88 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast89;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast89, &bitcast_src88, sizeof(bitcast89));
bitcast_src87 = ((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast89) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))));
uint64_t bitcast90;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast90, &bitcast_src87, sizeof(bitcast90));
double bitcast_src91;
bitcast_src91 = weakening_i_q_lim_u28_t_u29;
uint64_t bitcast92;
// cppcheck-suppress misra-c2012-21.15 ; representation-preserving bitcast
(void)memcpy(&bitcast92, &bitcast_src91, sizeof(bitcast92));
weakening_i_q_ref_u28_t_u29 = ((((((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast76) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) != (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast78) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))))) ? (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast80) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) : (((((sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) != (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) ? (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) : (((((((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast82) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) < (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) ? (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast84) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) : (((((sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) < (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast86) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))))) ? (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))) : (((((((bitcast90) & (9223372036854775808ULL))) != (0ULL))) ? (((((weakening_i_q_lim_u28_t_u29) != (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) != (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((weakening_i_q_lim_u28_t_u29) < (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (((((((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) < (weakening_i_q_lim_u28_t_u29))) ? (weakening_i_q_lim_u28_t_u29) : (((((((bitcast92) & (9223372036854775808ULL))) != (0ULL))) ? (((-1.0) * (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))) : (weakening_i_q_lim_u28_t_u29))))))))))) : (sqrt_f64(((((-1.0) * (caret_f64_i64_f1365eec(weakening_i_d_ref_u28_t_u29, 2LL)))) + (caret_f64_i64_f1365eec(config->i_max, 2LL))))))))))))));

/* equation i_q_ref = weakening₊i_q_ref(t) */
i_q_ref = weakening_i_q_ref_u28_t_u29;

/* equation speed_pi₊I(t)@4 = pre(speed_pi₊I(t)) */
self->speed_pi_I_u28_t_u29 = speed_pi_I_u28_t_u29;

/* equation first_tick@7 = pre(false; init=true) */
self->first_tick_7 = false;

/* equation voltage_filter₊v_f(t)@5 = pre(voltage_filter₊v_f(t)) */
self->voltage_filter_v_f_u28_t_u29 = voltage_filter_v_f_u28_t_u29;

/* equation first_tick@8 = pre(false; init=true) */
self->first_tick_8 = false;

/* equation speed_pi₊eI(t)@6 = pre(speed_pi₊eI(t)) */
self->speed_pi_eI_u28_t_u29 = speed_pi_eI_u28_t_u29;

/* equation first_tick@9 = pre(false; init=true) */
self->first_tick_9 = false;
}
actuator_controller_out result;
result.i_d_ref = i_d_ref;
result.i_q_ref = i_q_ref;
result.has_i_d_ref = clock1;
result.has_i_q_ref = clock1;
return result;
}
// cppcheck-suppress-end misra-c2012-8.7
/* C interface for @node top(x_ref::Float64, x::Float64, w::Float64, v_dc::Float64, clock1::Bool, config::SynchToolkit.SynchRuntime.Config) */
// cppcheck-suppress-begin misra-c2012-8.7 ; exported entry point
void actuator_controller_step_c(double x_ref, double x, double w, double v_dc, bool clock1, Config * config, double * i_d_ref, bool * has_i_d_ref, double * i_q_ref, bool * has_i_q_ref, actuator_controller_mem * self) {
actuator_controller_out result;
result = actuator_controller_step(x_ref, x, w, v_dc, clock1, config, self);
*has_i_d_ref = result.has_i_d_ref;
if (*has_i_d_ref) {
*i_d_ref = result.i_d_ref;
}
*has_i_q_ref = result.has_i_q_ref;
if (*has_i_q_ref) {
*i_q_ref = result.i_q_ref;
}
}
// cppcheck-suppress-end misra-c2012-8.7

/* reset for @node top at SynchToolkit/FUnNU/src/runtime_compiled.jl:76 */
// cppcheck-suppress-begin misra-c2012-8.7 ; exported entry point
void actuator_controller_reset(actuator_controller_mem* self) {
/* equation first_tick@7 = pre(false; init=true) */
self->first_tick_7 = true;

/* equation first_tick@8 = pre(false; init=true) */
self->first_tick_8 = true;

/* equation first_tick@9 = pre(false; init=true) */
self->first_tick_9 = true;
}
// cppcheck-suppress-end misra-c2012-8.7

const size_t actuator_controller_state_size = sizeof(actuator_controller_mem);
