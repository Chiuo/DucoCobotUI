#ifndef _DUCOCOBOTRPC
#define _DUCOCOBOTRPC
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <thread>
#include <list>
#include <cstdint>

namespace apache {
	namespace thrift {
		namespace transport {
			class TSocket;
			class TTransport;
		}
	}
}
namespace apache {
	namespace thrift {
		namespace protocol {
			class TProtocol;
		}
	}
}
class RPCRobotClient;
namespace DucoRPC {
/**
 * @brief 鏈哄櫒浜虹姸鎬佷俊鎭? */
enum StateRobot {
    SR_Start = 0,
    SR_Initialize = 1,
    SR_Logout = 2,
    SR_Login = 3,
    SR_PowerOff = 4,
    SR_Disable = 5,
    SR_Enable = 6
};

/**
 * @brief 绋嬪簭鐘舵€佷俊鎭? */
enum StateProgram {
    SP_Stopped = 0,
    SP_Stopping = 1,
    SP_Running = 2,
    SP_Paused = 3,
    SP_Pausing = 4
};


/**
 * @brief 鏈哄櫒浜烘搷浣滄ā寮忎俊鎭? */
enum OperationMode {
    kManual = 0,
    kAuto = 1,
    kRemote = 2
};

/**
 * @brief 浠诲姟鐘舵€佷俊鎭? */
enum TaskState {
    ST_Idle = 0,
    ST_Running = 1,
    ST_Paused = 2,
    ST_Stopped = 3,
    ST_Finished = 4,
    ST_Interrupt = 5,
    ST_Error = 6,
    ST_Illegal = 7,
    ST_ParameterMismatch = 8
};

/**
 * @brief 瀹夊叏鎺у埗鍣ㄧ姸鎬佷俊鎭? */
enum SafetyState {
    SS_INIT = 0,
    SS_WAIT = 2,
    SS_CONFIG = 3,
    SS_POWER_OFF = 4,
    SS_RUN = 5,
    SS_RECOVERY = 6,
    SS_STOP2 = 7,
    SS_STOP1 = 8,
    SS_STOP0 = 9,
    SS_MODEL = 10,
    SS_REDUCE = 12,
    SS_BOOT = 13,
    SS_FAIL = 14,
    SS_UPDATE = 99
};

// 鏈哄櫒浜虹Щ鍔ㄨ繃绋嬩腑瀵规帶鍒舵煖鐨処O鎿嶄綔鏁版嵁
struct OP{
    char time_or_dist_1 = 0;       // 杞ㄨ抗璧峰鐐硅Е鍙戠被鍨? 0:涓嶅惎鐢? 1:鏃堕棿瑙﹀彂, 2:璺濈瑙﹀彂
    char trig_io_1 = 1;            // 杞ㄨ抗瑙﹀彂鎺у埗鏌淚O鐨勮緭鍑哄簭鍙? 鑼冨洿1-16
    bool trig_value_1 = 0;         // 杞ㄨ抗瑙﹀彂鎺у埗鏌淚O鐨勭數骞抽珮浣? false:浣庣數骞? true:楂樼數骞?
double trig_time_1 = 0;        // 褰搕ime_or_dist_1涓?鏃? 浠ｈ〃杞ㄨ抗杩愯澶氬皯鏃堕棿闀垮害瑙﹀彂IO,鍗曚綅: ms
    double trig_dist_1 = 0;        // 褰搕ime_or_dist_1涓?鏃? 浠ｈ〃杞ㄨ抗杩愯澶氬皯璺濈闀垮害瑙﹀彂IO,鍗曚綅: m
    std::string trig_event_1 = ""; // 杞ㄨ抗瑙﹀彂鐨勭敤鎴疯嚜瀹氫箟浜嬩欢鍚嶇О
    char time_or_dist_2 = 0;       // 杞ㄨ抗缁撴潫鐐硅Е鍙戠被鍨? 0:涓嶅惎鐢? 1:鏃堕棿瑙﹀彂, 2:璺濈瑙﹀彂
    char trig_io_2 = 1;            // 杞ㄨ抗瑙﹀彂鎺у埗鏌淚O鐨勮緭鍑哄簭鍙? 鑼冨洿1-16
    bool trig_value_2 = 0;         // 杞ㄨ抗瑙﹀彂鎺у埗鏌淚O鐨勭數骞抽珮浣? false:浣庣數骞? true:楂樼數骞?
double trig_time_2 = 0;        // 褰搕ime_or_dist_2涓?鏃? 褰搕rig_time_2 >= 0鏃? 浠ｈ〃杞ㄨ抗杩愯鍓╀綑澶氬皯鏃堕棿闀垮害瑙﹀彂IO,鍗曚綅: ms; 褰搕rig_time_2 < 0鏃? 浠ｈ〃浠ｈ〃杞ㄨ抗杩愯缁撴潫鍚庡灏戞椂闂撮暱搴﹁Е鍙慖O
    double trig_dist_2 = 0;        // 褰搕ime_or_dist_2涓?鏃? 褰搕rig_ dist _2 >= 0鏃? 浠ｈ〃杞ㄨ抗杩愯鍓╀綑澶氬皯璺濈闀垮害瑙﹀彂IO,鍗曚綅: m;褰搕rig_ dist _2 < 0鏃? 浠ｈ〃浠ｈ〃杞ㄨ抗杩愯缁撴潫鍚庡灏戣窛绂婚暱搴﹁Е鍙慖O
    std::string trig_event_2 = ""; // 杞ㄨ抗瑙﹀彂鐨勭敤鎴疯嚜瀹氫箟浜嬩欢鍚嶇О
    char time_or_dist_3 = 0;       // 杞ㄨ抗鏆傚仠鎴栧仠姝㈣Е鍙戠被鍨? 0锛氫笉鍚敤, 1锛氭椂闂磋Е鍙戙€?
char trig_io_3 = 1;            // 杞ㄨ抗瑙﹀彂鎺у埗鏌淚O鐨勮緭鍑哄簭鍙? 鑼冨洿1-16
    bool trig_value_3 = 0;         // 杞ㄨ抗瑙﹀彂鎺у埗鏌淚O鐨勭數骞抽珮浣? false:浣庣數骞? true:楂樼數骞?
double trig_time_3 = 0;        // 褰搕ime_or_dist_3涓?鏃? 褰搕rig_time_3 >= 0鏃? 浠ｈ〃浠诲姟鏆傚仠鎴栧仠姝㈠灏戞椂闂磋Е鍙慖O,鍗曚綅: ms;
    double trig_dist_3 = 0;        // 涓嶉€傜敤
    std::string trig_event_3 = ""; // 杞ㄨ抗瑙﹀彂鐨勭敤鎴疯嚜瀹氫箟浜嬩欢鍚嶇О
};

// 鏈哄櫒浜虹浉鍏充俊鎭?
struct RobotStatusList{
    std::vector<double>  jointExpectPosition;   // 鐩爣鍏宠妭浣嶇疆
    std::vector<double>  jointExpectVelocity;   // 鐩爣瑙掗€熷害
    std::vector<double>  jointExpectAccelera;   // 鐩爣瑙掑姞閫熷害
    std::vector<double>  jointActualPosition;   // 瀹為檯鍏宠妭浣嶇疆
    std::vector<double>  jointActualVelocity;   // 瀹為檯瑙掗€熷害
    std::vector<double>  jointActualAccelera;   // 瀹為檯瑙掑姞閫熷害
    std::vector<double>  jointActualCurrent;    // 瀹為檯鍏宠妭鐢垫祦
    std::vector<double>  jointTemperature;      // 瀹為檯鍏宠妭娓╁害
    std::vector<double>  driverTemperature;     // 鏈娇鐢?
std::vector<double>  cartExpectPosition;    // 鐩爣鏈浣嶅Э
    std::vector<double>  cartExpectVelocity;    // 鐩爣鏈閫熷害
    std::vector<double>  cartExpectAccelera;    // 鐩爣鏈鍔犻€熷害
    std::vector<double>  cartActualPosition;    // 瀹為檯鏈浣嶅Э
    std::vector<double>  cartActualVelocity;    // 瀹為檯鏈閫熷害
    std::vector<double>  cartActualAccelera;    // 瀹為檯鏈鍔犻€熷害
    std::vector<bool>    slaveReady;            // 浠庣珯鐘舵€?
bool    collision;       // 鏄惁鍙戠敓纰版挒
    int8_t  collisionAxis;   // 鍙戠敓纰版挒鐨勫叧鑺?
bool    emcStopSignal;   // 鏈娇鐢?
int8_t  robotState;// 鏈哄櫒浜虹姸鎬?
int32_t robotError;      // 鏈哄櫒浜洪敊璇爜
    std::vector<double>  jointAuxiliaryPosition;    // 鍏宠妭杈呭姪浣嶇疆
    std::vector<double>  jointDynamicTorque;        // 鍏宠妭鍔ㄦ€佹壄鐭?
std::vector<double>  jointGravityTorque;        // 鍏宠妭閲嶅姏鎵煩
    std::vector<double>  jointActualTorque;         // 鍏宠妭瀹為檯鎵煩
    std::vector<double>  jointExtraTorque;          // 鍏宠妭棰濆鎵煩
};

// IO鍜屽瘎瀛樺櫒鐩稿叧淇℃伅
struct IOStatusList{
    std::vector<double>  analogCurrentOutputs;  // 妯℃嫙鐢垫祦杈撳嚭
    std::vector<double>  analogVoltageOutputs;  // 妯℃嫙鐢靛帇杈撳嚭
    std::vector<double>  analogCurrentInputs;   // 妯℃嫙鐢垫祦杈撳叆
    std::vector<double>  analogVoltageInputs;   // 妯℃嫙鐢靛帇杈撳叆
    std::vector<bool>    digitalInputs;         // 閫氱敤鏁板瓧杈撳叆
    std::vector<bool>    digitalOutputs;        // 閫氱敤鏁板瓧杈撳嚭
    std::vector<bool>    toolIOIn;              // 宸ュ叿鏁板瓧杈撳叆
    std::vector<bool>    toolIOOut;             // 宸ュ叿鏁板瓧杈撳嚭
    std::vector<bool>    toolButton;            // 宸ュ叿鏈鎸夐敭
    std::vector<bool>    funRegisterInputs;     // 鍔熻兘瀵勫瓨鍣ㄨ緭鍏?
std::vector<bool>    funRegisterOutputs;    // 鍔熻兘瀵勫瓨鍣ㄨ緭鍑?
std::vector<bool>    boolRegisterInputs;// bool瀵勫瓨鍣ㄨ緭鍏?
std::vector<bool>    boolRegisterOutputs;   // bool瀵勫瓨鍣ㄨ緭鍑?
std::vector<int16_t> wordRegisterInputs;    // word瀵勫瓨鍣ㄨ緭鍏?
std::vector<int16_t> wordRegisterOutputs;   // word瀵勫瓨鍣ㄨ緭鍑?
std::vector<double>  floatRegisterInputs;   // float瀵勫瓨鍣ㄨ緭鍏?
std::vector<double>  floatRegisterOutputs;  // float瀵勫瓨鍣ㄨ緭鍑?;
};
// 鏈哄櫒浜虹偣鍔ㄧ浉鍏充俊鎭?
struct MoveJogTaskParams
{
    int32_t jog_direction;  // 杩愬姩鏂瑰悜, 0:姝ｆ柟鍚? 1:璐熸柟鍚?
int32_t jog_type;       // 1: 绌洪棿鐐瑰姩, 2: 鍏宠妭鐐瑰姩
    int32_t axis_num;       // 鍏宠妭绱㈠紩鍙? 0--5
    double vel;             // 閫熷害鐧惧垎姣?
int32_t jog_coordinate; // 鍙傝€冨潗鏍囩郴, 0: 涓栫晫, 1: 鍩哄骇, 2: 宸ュ叿, 3: 宸ヤ欢
    bool use_step;          // 鏄惁姝ヨ繘妯″紡, true: 姝ヨ繘, false: 杩炵画
    double step_jointValue; // 鍏宠妭鍜岀┖闂碦X/RY/RZ姝ヨ繘寮у害, 鍗曚綅: rad
    double step_cartvalue;  // 绌洪棿X/Y/Z姝ヨ繘璺濈, 鍗曚綅: m
};

// 鍙揪鎬ф娴嬬浉鍏充俊鎭?
struct ReachabilityParams
{
    bool result;              // 鍙揪鎬х‘璁ょ粨鏋? true: 鍙揪, false: 涓嶅彲杈?
int32_t index;            // 涓嶅彲杈炬椂涓嶅彲杈剧偣鐨勭储寮曞彿
    int32_t singularity_type; // 濂囧紓绫诲瀷, 0: 涓嶅寮? 1: 鑲╅儴濂囧紓, 2: 鑲橀儴濂囧紓, 3: 鑵曢儴濂囧紓, 4: 瓒呭嚭绌洪棿
};

// 澶栭儴杞村弽棣堜俊鎭?
struct EAxisInfo
{
    std::string scheme_name;    // 澶栭儴杞存柟妗堝悕绉?
int32_t status;             // 婵€娲荤姸鎬?
double pos;// 褰撳墠浣嶇疆
    double vel;                 // 褰撳墠绉诲姩閫熷害
    double acc;                 // 褰撳墠鍔犻€熷害
};

// 瀹炴椂鏁版嵁
struct RealTimeData
{
    std::vector<double>  joint_pos_cmd;           // 鍏宠妭浣嶇疆瀹炴椂鎸囦护, 浠呭湪瀹炴椂鎺у埗妯″紡涓哄叧鑺備綅缃椂鐢熸晥
    std::vector<double>  joint_vel_cmd;           // 鍏宠妭閫熷害瀹炴椂鎸囦护, 浠呭湪瀹炴椂鎺у埗妯″紡涓哄叧鑺傞€熷害鏃剁敓鏁?
std::vector<double>  joint_torq_cmd;          // 鍏宠妭鍔涚煩鎺у埗鎸囦护, 棰勭暀
    std::vector<double>  cart_pos_tool_wobj_cmd;  // 绗涘崱灏斾綅缃疄鏃舵寚浠? 瀵瑰簲褰撳墠鏈哄櫒浜哄伐鍏峰潗鏍囩郴鍦ㄥ伐浠跺潗鏍囩郴涓嬬殑浣嶇疆, 浠呭湪瀹炴椂鎺у埗妯″紡鏈瑳鍗″皵浣嶇疆鏃剁敓鏁?
std::vector<double>  cart_vel_tool_wobj_cmd;  // 绗涘崱灏旈€熷害瀹炴椂鎸囦护, 瀵瑰簲褰撳墠鏈哄櫒浜哄伐鍏峰潗鏍囩郴鍦ㄥ伐浠跺潗鏍囩郴涓嬬殑閫熷害, 浠呭湪瀹炴椂鎺у埗妯″紡鏈瑳鍗″皵閫熷害鏃剁敓鏁?
std::vector<double>  cart_ft_cmd;// 绗涘崱灏斿姏鍜屽姏鐭╂帶鍒舵寚浠? 棰勭暀
    bool status;                                  // 鎺у埗鎸囦护鍒锋柊鐘舵€? 鏇存柊鏈哄櫒浜烘帶鍒舵寚浠ゆ椂缁檛rue
};

// 璺緞鐐瑰拰OP鎿嶄綔
struct PointOP
{
    std::vector<double>  pos;  // 绗涘崱灏斾綅缃?
OP op;                     // 璇ヤ綅缃搴旂殑OP鎿嶄綔
    double vel;                // 閫熷害
    double blend_time;         // 铻嶅悎鏃堕棿
    double dwell_time;         // 椹荤暀鏃堕棿
};

struct TrajTimeParams
{
    std::vector<double> start;    // 璧风偣
    std::vector<double> target;   // 缁堢偣
    std::vector<double> middle;   // 涓棿鐐?
std::vector<double> qnear;    // 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害
    int32_t type;                 // 杩愬姩绫诲瀷 0:movej, 1:movej2, 2:movej_pose, 3:movej_pose2, 4:movel, 5:movec, 6:movetcp
    double vel;                   // 閫熷害
    double acc;                   // 鍔犻€熷害
    bool circle;                  // 鏄惁鏁村渾
    int32_t scale;                // 绗涘崱灏旂┖闂存鏌ュ鐐瑰昂搴?
std::string tool;             // 宸ュ叿鍧愭爣绯诲悕绉?
std::string wobj;// 宸ヤ欢鍧愭爣绯诲悕绉?
};

struct PathOffsetResult
{
    std::vector< std::vector<double> > path_result; // 鍋忕Щ涔嬪悗鐨勮矾寰勭偣搴忓垪
    int32_t status_code;  // 浠诲姟鐘舵€佷俊鎭? 鍙傝€僒askState
};

struct PathPoint
{
    std::vector<double> point;   // 鍏宠妭鐨勫姬搴︽垨鑰呯瑳鍗″皵绌洪棿浣嶅Э, 鍗曚綅: rad, m
    int type;                    // 杩愬姩绫诲瀷, 0: 鍏宠妭杩愬姩(movej2), 1: 鐩寸嚎杩愬姩(movel)
    double vel;                  // type = 0鏃朵唬琛ㄥ叧鑺傝閫熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
                                 // type = 1鏃朵唬琛ㄦ湯绔€熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
    double acc;                  // type = 0鏃朵唬琛ㄥ叧鑺傝鍔犻€熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
                                 // type = 1鏃朵唬琛ㄦ湯绔姞閫熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
    double rad;                  // 铻嶅悎鍗婂緞, 鍗曚綅: m, rad = 0鏃惰〃绀烘棤铻嶅悎, rad > 0鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?
std::string tool;            // 宸ュ叿鍧愭爣绯诲悕绉? type = 0鏃朵笉闇€瑕佽祴鍊?
std::string wobj;// 宸ヤ欢鍧愭爣绯诲悕绉? type = 0鏃朵笉闇€瑕佽祴鍊?
};

class DucoCobot
{
public:
	/**
     * @brief 鍒涘缓鏈哄櫒浜鸿繙绋嬭繛鎺ョ殑瀹炰緥
     * @param ip 鏈哄櫒浜篒P
     * @param port 鏈哄櫒浜虹鍙?7003)
     */
	DucoCobot(std::string ip, unsigned int port);
	/**
     * @brief 杩炴帴鏈哄櫒浜?     * @return -1:鎵撳紑澶辫触; 0:鎵撳紑鎴愬姛
     */
    int32_t open();
    /**
     * @brief 鏂紑鏈哄櫒浜鸿繛鎺?     * @return -1:鎵撳紑澶辫触; 0:鎵撳紑鎴愬姛
     */
    int32_t close();
    /**
     * @brief 鏈哄櫒浜轰笂鐢?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t power_on(bool block) ;
	/**
     * @brief 鏈哄櫒浜轰笅鐢?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t power_off(bool block) ;
    /**
     * @brief 鏈哄櫒浜轰笂浣胯兘
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t enable(bool block) ;
    /**
     * @brief 鏈哄櫒浜轰笅浣胯兘
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t disable(bool block) ;
    /**
     * @brief 鏈哄櫒浜哄叧鏈?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t shutdown(bool block) ;
    /**
     * @brief 鍋滄鎵€鏈変换鍔?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t stop(bool block) ;
    /**
     * @brief 鏆傚仠鎵€鏈変换鍔?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t pause(bool block) ;
    /**
     * @brief 鎭㈠鎵€鏈夋殏鍋滅殑浠诲姟
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t resume(bool block) ;
    /**
     * @brief 杩愯绋嬪簭鑴氭湰
     * @param name  鑴氭湰绋嬪簭鍚嶇О
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t run_program(const std::string& name, bool block) ;
    /**
     * @brief 璁剧疆宸ュ叿鏈鐩稿浜庢硶鍏伴潰鍧愭爣绯荤殑鍋忕Щ, 璁剧疆鎴愬姛鍚? 
	 *        鍚庣画杩愬姩鍑芥暟涓殑TCP璁剧疆涓鸿TCP鎴栬€呬负绌烘椂,浣跨敤璇CP鍙傛暟
     * @param name           宸ュ叿鍧愭爣绯荤殑鍚嶅瓧    
     * @param tool_offset    宸ュ叿TCP鍋忕Щ閲?[x_off, y_off,z_off,rx,ry,rz], 鍗曚綅: m, rad
     * @param payload        鏈璐熻浇璐ㄩ噺, 璐ㄥ績, [mass,x_cog,y_cog,z_cog], 鍗曚綅: kg, m
     * @param inertia_tensor 鏈宸ュ叿鎯噺鐭╅樀鍙傛暟, 鍙傛暟1-6鍒嗗埆瀵瑰簲鐭╅樀xx銆亁y銆亁z銆亂y銆亂z銆亃z鍏冪礌, 鍗曚綅: kg*m^2
     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_tool_data(const std::string& name, const std::vector<double> & tool_offset, const std::vector<double> & payload, const std::vector<double>& inertia_tensor) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傛湁鏁堢殑鏈宸ュ叿鐨勫亸绉婚噺
     * @param _return TCP鍋忕Щ閲忎俊鎭?鍗曚綅: m, rad
     */
    void get_tcp_offset(std::vector<double> & _return) ;
    /**
     * @brief 璁剧疆宸ヤ欢鍧愭爣绯?     * @param name 宸ヤ欢鍧愭爣绯诲悕绉?     * @param wobj 宸ヤ欢鍧愭爣绯?     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_wobj(const std::string& name, const std::vector<double> & wobj) ;
    /**
     * @brief 鍩轰簬褰撳墠鐨勫伐浠跺潗鏍囩郴璁剧疆涓€涓亸绉婚噺, 鍚庣画鐨刴ove绫昏剼鏈殑鍙傝€冨伐浠跺潗鏍囩郴涓婇兘灏嗘坊鍔犺繖涓亸绉婚噺
     * @param wobj 宸ヤ欢鍧愭爣绯荤浉瀵逛簬鍩哄潗鏍囩郴鐨勪綅绉? 鍗曚綅: m, rad
     * @param active 鏄惁鍚敤
     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_wobj_offset(const std::vector<double> & wobj, bool active) ;
    /**
     * @brief 璁＄畻鏈烘鑷傜殑姝ｈ繍鍔ㄥ, 姹傝В缁欏畾TCP鍦ㄧ粰瀹歸obj涓嬬殑鍊?     * @param _return         鏈濮挎€佸垪琛╗x,y,z,rx,ry,rz]
     * @param joints_position 闇€瑕佽绠楁瑙ｇ殑鍏宠妭瑙? 鍗曚綅: rad
     * @param tool            宸ュ叿鍧愭爣绯讳俊鎭?tcp鍋忕Щ閲廩x_off,y_off,z_off,rx,ry,rz], 鍗曚綅:m, rad, 涓虹┖浣跨敤褰撳墠tcp鍊?     * @param wobj            宸ヤ欢鍧愭爣绯荤浉瀵逛簬鍩哄潗鏍囩郴鐨勪綅绉籟x, y, z, rx, ry, rz], 鍗曚綅:m, rad, 涓虹┖浣跨敤褰撳墠wobj
     */
    void cal_fkine(std::vector<double> & _return, const std::vector<double> & joints_position, const std::vector<double> & tool, const std::vector<double> & wobj) ;
    /**
     * @brief 璁＄畻杩愬姩瀛﹂€嗚В, 鍦ㄦ眰瑙ｈ繃绋嬩腑, 浼氶€夊彇闈犺繎褰撳墠鏈烘鑷傚叧鑺備綅缃殑瑙?     * @param _return   鍏宠妭浣嶇疆鍒楄〃[q1,q2,q3,q4,q5,q6]
     * @param p      闇€瑕佽绠楃殑鏈浣嶅Э鍦ㄨ缃伐浠跺潗鏍囩郴鐨勫€?鍖呭惈褰撳墠鏈夋晥鐨勫伐鍏峰亸绉婚噺, 鍗曚綅:m,rad
     * @param q_near 鐢ㄤ簬璁＄畻閫嗚繍鍔ㄥ鐨勫弬鑰冨叧鑺備綅缃?涓虹┖浣跨敤褰撳墠鍏宠妭鍊?     * @param tool   宸ュ叿鍧愭爣绯讳俊鎭?tcp鍋忕Щ閲廩x_off,y_off,z_off,rx,ry,rz], 鍗曚綅:m, rad, 涓虹┖浣跨敤褰撳墠tcp鍊?     * @param wobj   宸ヤ欢鍧愭爣绯荤浉瀵逛簬鍩哄潗鏍囩郴鐨勪綅绉籟x, y, z, rx, ry, rz], 鍗曚綅:m, rad, 涓虹┖浣跨敤褰撳墠wobj
     */
    void cal_ikine(std::vector<double> & _return, const std::vector<double> & p, const std::vector<double> & q_near, const std::vector<double> & tool, const std::vector<double> & wobj) ;
    /**
     * @brief 璁剧疆閫氱敤IO杈撳嚭鐨勪俊鍙风被鍨?     * @param num         鎺у埗鏌滀笂鐨処O杈撳嚭鍙ｅ簭鍙? 鑼冨洿浠?-16
     * @param type        杈撳嚭鐨勪俊鍙风被鍨? 0: 楂樹綆鐢靛钩, 1: 鑴夊啿
     * @param freq        鑴夊啿棰戠巼(Hz)
     * @param duty_cycle  鑴夊啿鍗犵┖姣?%)
     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_digital_output_mode(const int16_t num, const int16_t type, const int32_t freq, const int32_t duty_cycle);
    /**
     * @brief 璇ュ嚱鏁板彲鎺у埗鎺у埗鏌滀笂鐨処O杈撳嚭鍙ｇ殑楂樹綆鐢靛钩
     * @param num   鎺у埗鏌滀笂鐨処O杈撳嚭鍙ｅ簭鍙? 鑼冨洿浠?-16
     * @param value true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t set_standard_digital_out(int16_t num, bool value, bool block) ;
    /**
     * @brief set_tool_digital_out
     * @param num   鏈烘鑷傛湯绔殑IO杈撳嚭鍙ｅ簭鍙? 鑼冨洿浠?-2
     * @param value true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t set_tool_digital_out(int16_t num, bool value, bool block) ;
    /**
     * @brief 鑾峰彇鎺у埗鏌滀笂閫氱敤IO杈撳嚭鍙ｇ殑楂樹綆鐢靛钩, 杩斿洖true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param num 鎺у埗鏌滀笂鐨処O杈撳嚭鍙ｅ簭鍙? 鑼冨洿浠?-16
     * @return true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     */
    bool get_standard_digital_out(int16_t num) ;
    /**
     * @brief 璇诲彇鎺у埗鏌滀笂鐨勭敤鎴稩O杈撳叆鍙ｇ殑楂樹綆鐢靛钩, 杩斿洖true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param num 鎺у埗鏌滀笂鐨処O杈撳叆鍙ｅ簭鍙? 鑼冨洿浠?-16
     * @return true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     */
    bool get_standard_digital_in(int16_t num) ;
    /**
     * @brief 璇诲彇鏈烘鑷傛湯绔殑IO杈撳叆鍙ｇ殑楂樹綆鐢靛钩, 杩斿洖true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param num 鏈烘鑷傛湯绔殑IO杈撳嚭鍙ｅ簭鍙? 鑼冨洿浠?-2
     * @return true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     */
    bool get_tool_digital_in(int16_t num) ;
    /**
     * @brief 璇诲彇鏈烘鑷傛湯绔殑IO杈撳叆鍙ｇ殑楂樹綆鐢靛钩, 杩斿洖true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param num 鏈烘鑷傛湯绔殑IO杈撳嚭鍙ｅ簭鍙? 鑼冨洿浠?-2
     * @return true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     */
    bool get_tool_digital_out(int16_t num) ;
    /**
     * @brief 璇诲彇鎺у埗鏌滀笂鐨勬ā鎷熺數鍘嬭緭鍏?     * @param num 鎺у埗鏌滀笂鐨勬ā鎷熺數鍘嬮€氶亾搴忓彿, 鑼冨洿浠?-4
     * @return 瀵瑰簲閫氶亾鐨勬ā鎷熺數鍘嬪€?     */
    double get_standard_analog_voltage_in(int16_t num) ;
    /**
     * @brief 璇诲彇鏈烘鑷傛湯绔殑妯℃嫙鐢靛帇杈撳叆
     * @param num 鏈烘鑷傛湯绔殑妯℃嫙鐢靛帇閫氶亾搴忓彿, 鑼冨洿浠?-2
     * @return 瀵瑰簲閫氶亾鐨勬ā鎷熺數鍘嬪€?     */
    double get_tool_analog_voltage_in(int16_t num) ;
    /**
     * @brief 璇诲彇鎺у埗鏌滀笂鐨勬ā鎷熺數娴佽緭鍏?     * @param num 鎺у埗鏌滀笂鐨勬ā鎷熺數娴侀€氶亾搴忓彿, 鑼冨洿浠?-4
     * @return 瀵瑰簲閫氶亾鐨勬ā鎷熺數娴佸€?     */
    double get_standard_analog_current_in(int16_t num) ;
    /**
     * @brief 璇诲彇鎺у埗鏌滃姛鑳借緭鍏O楂樹綆鐢靛钩, 杩斿洖true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param num 鎺у埗鏌滃姛鑳絀O杈撳叆鍙ｅ簭鍙? 鑼冨洿浠?-8
     * @return true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     */
    bool get_function_digital_in(int16_t num) ;
    /**
     * @brief 璇诲彇鎺у埗鏌滃姛鑳借緭鍑篒O楂樹綆鐢靛钩, 杩斿洖true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     * @param num 鎺у埗鏌滃姛鑳絀O杈撳嚭鍙ｅ簭鍙? 鑼冨洿浠?-8
     * @return true涓洪珮鐢靛钩, false涓轰綆鐢靛钩
     */
    bool get_function_digital_out(int16_t num) ;
    /**
     * @brief 璇诲彇鍔熻兘杈撳叆瀵勫瓨鍣ㄧ殑鍊?     * @param num 鍐呴儴瀵勫瓨鍣ㄥ簭鍙? 鑼冨洿浠?-16
     * @return bool瀵勫瓨鍣ㄧ殑鍊?     */
    bool get_function_reg_in(int16_t num);
    /**
     * @brief 璇诲彇鍔熻兘杈撳嚭瀵勫瓨鍣ㄧ殑鍊?     * @param num 鍐呴儴瀵勫瓨鍣ㄥ簭鍙? 鑼冨洿浠?-16
     * @return bool瀵勫瓨鍣ㄧ殑鍊?     */
    bool get_function_reg_out(int16_t num);
    /**
     * @brief 485绔彛璇诲彇闀垮害涓簂en鐨勫瓧鑺傛暟鎹?     * @param data 璇诲彇鍒扮殑鏁版嵁, 鏈鍒版暟鎹繑鍥炵┖鍒楄〃
     * @param len 璇诲彇鐨勯暱搴?     */
    void read_raw_data_485(std::vector<int8_t> & _return, int32_t len) ;
    /**
     * @brief 鍖归厤澶磆ead鍜屽熬tail璇诲彇鍒颁竴甯у尮閰嶇殑鏁版嵁
     * @param data 璇诲彇鍒扮殑鏁版嵁, 鏈鍒版暟鎹繑鍥炵┖鍒楄〃
     * @param head 闇€瑕佸尮閰嶇殑澶存暟鎹?     * @param tail 闇€瑕佸尮閰嶇殑灏炬暟鎹?     */
    void read_raw_data_485_ht(std::vector<int8_t> & _return, const std::vector<int8_t> & head, const std::vector<int8_t> & tail) ;
    /**
     * @brief 鍖归厤澶磆ead鍚庤鍙栧埌闀垮害涓簂en鐨勪竴甯ф暟鎹?     * @param data 璇诲彇鍒扮殑鏁版嵁, 鏈鍒版暟鎹繑鍥炵┖鍒楄〃
     * @param head 闇€瑕佸尮閰嶇殑澶存暟鎹?     * @param len  闇€瑕佽鍙栫殑闀垮害
     */
    void read_raw_data_485_h(std::vector<int8_t> & _return, const std::vector<int8_t> & head, int32_t len) ;
    /**
     * @brief 485鍐欏師鐢熸暟鎹? 灏嗚〃value涓殑鏁版嵁鍐欏叆485绔彛
     * @param data 闇€瑕佸啓鍏ョ殑鏁版嵁鍒楄〃
     * @return true:鎴愬姛, false:澶辫触
     */
    bool write_raw_data_485(const std::vector<int8_t> & data) ;
    /**
     * @brief 485鍐欏師鐢熸暟鎹? 灏嗗垪琛╲alue涓殑鏁版嵁鍔犱笂head鍐欏叆485绔彛
     * @param data 闇€瑕佸啓鍏ョ殑鏁版嵁鍒楄〃
     * @param head 闇€瑕佹坊鍔犵殑澶?     * @return true:鎴愬姛, false:澶辫触
     */
    bool write_raw_data_485_h(const std::vector<int8_t> & data, const std::vector<int8_t> & head) ;
    /**
     * @brief 485鍐欏師鐢熸暟鎹? 灏嗗垪琛╲alue涓殑鏁版嵁鍔犱笂澶磆ead鍜屽熬tail鍐欏叆485绔彛
     * @param data 鍐欏叆鐨勬暟鎹垪琛?     * @param head 闇€瑕佹坊鍔犵殑澶?     * @param tail 闇€瑕佹坊鍔犵殑灏?     * @return true:鎴愬姛, false:澶辫触
     */
    bool write_raw_data_485_ht(const std::vector<int8_t> & data, const std::vector<int8_t> & head, const std::vector<int8_t> & tail) ;
    /**
     * @brief 鏈485绔彛璇诲彇闀垮害涓簂en鐨勫瓧鑺傛暟鎹?     * @param data 璇诲彇鍒扮殑鏁版嵁, 鏈鍒版暟鎹繑鍥炵┖鍒楄〃
     * @param len  闇€瑕佽鍙栫殑闀垮害
     */
    void tool_read_raw_data_485(std::vector<int8_t> & _return, int32_t len) ;
    /**
     * @brief 鏈485鍖归厤澶磆ead鍚庤鍙栧埌闀垮害涓簂en鐨勪竴甯ф暟鎹?     * @param data 璇诲彇鍒扮殑鏁版嵁, 鏈鍒版暟鎹繑鍥炵┖鍒楄〃
     * @param head 闇€瑕佸尮閰嶇殑澶存暟鎹?     * @param len  闇€瑕佽鍙栫殑闀垮害
     */
    void tool_read_raw_data_485_h(std::vector<int8_t> & _return, const std::vector<int8_t> & head, int32_t len) ;
    /**
     * @brief 鏈485鍖归厤澶磆ead鍜屽熬tail璇诲彇鍒颁竴甯у尮閰嶇殑鏁版嵁
     * @param data 璇诲彇鍒扮殑鏁版嵁, 鏈鍒版暟鎹繑鍥炵┖鍒楄〃
     * @param head 闇€瑕佸尮閰嶇殑澶存暟鎹?     * @param tail 闇€瑕佸尮閰嶇殑灏炬暟鎹?     */
    void tool_read_raw_data_485_ht(std::vector<int8_t> & _return, const std::vector<int8_t> & head, const std::vector<int8_t> & tail) ;
    /**
     * @brief 鏈485鍐欏師鐢熸暟鎹? 灏哾ata鍐欏叆485绔彛
     * @param data 鍐欏叆鐨勬暟鎹垪琛?     * @return true:鎴愬姛, false:澶辫触
     */
    bool tool_write_raw_data_485(const std::vector<int8_t> & data) ;
    /**
     * @brief 鏈485鍐欏師鐢熸暟鎹? 灏哾ata涓殑鏁版嵁鍔犱笂head鍐欏叆485绔彛
     * @param data 鍐欏叆鐨勬暟鎹垪琛?     * @param head 娣诲姞鐨勫ご
     * @return true:鎴愬姛, false:澶辫触
     */
    bool tool_write_raw_data_485_h(const std::vector<int8_t> & data, const std::vector<int8_t> & head) ;
    /**
     * @brief 鏈485鍐欏師鐢熸暟鎹? 灏唙alue涓殑鏁版嵁鍔犱笂澶磆ead鍜屽熬tail鍐欏叆485绔彛
     * @param data 鍐欏叆鐨勬暟鎹垪琛?     * @param head 娣诲姞鐨勫ご
     * @param tail 娣诲姞鐨勫熬
     * @return true:鎴愬姛, false:澶辫触
     */
    bool tool_write_raw_data_485_ht(const std::vector<int8_t> & data, const std::vector<int8_t> & head, const std::vector<int8_t> & tail) ;
    /**
     * @brief 璇诲彇涓€甯an鐨勫瓧鑺傛暟鎹?     * @param data 璇诲彇鍒扮殑鏁版嵁, 鏈鍒版暟鎹繑鍥炵┖鍒楄〃, 璇诲埌鏁版嵁鏃? 鍒楄〃鐨勭涓€涓暟鎹负鍙戦€佺鐨刢an甯d
     */
    void read_raw_data_can(std::vector<int8_t> & _return) ;
    /**
     * @brief can鍐欏抚涓篿d, 鏁版嵁涓篸ata鐨勫師鐢熸暟鎹?     * @param id   鏁版嵁甯х殑id
     * @param data 鍙戦€佺殑鏁版嵁鍒楄〃
     * @return true:鎴愬姛, false:澶辫触
     */
    bool write_raw_data_can(int32_t id, const std::vector<int8_t> & data) ;
    /**
     * @brief 璇诲彇bool瀵勫瓨鍣ㄧ殑鍊?     * @param num 瀵勫瓨鍣ㄥ簭鍙? num鑼冨洿涓?-64
     * @return true or false
     */
    bool read_bool_reg(int16_t num) ;
    /**
     * @brief 璇诲彇word瀵勫瓨鍣ㄧ殑鍊?     * @param num 瀵勫瓨鍣ㄥ簭鍙? num鑼冨洿涓?-32
     * @return 瀵勫瓨鍣ㄧ殑鍊?     */
    int32_t read_word_reg(int16_t num) ;
    /**
     * @brief 璇诲彇float瀵勫瓨鍣ㄧ殑鍊?     * @param num 瀵勫瓨鍣ㄥ簭鍙? num鑼冨洿涓?-32
     * @return 瀵勫瓨鍣ㄧ殑鍊?     */
    double read_float_reg(int16_t num) ;
    /**
     * @brief 淇敼bool瀵勫瓨鍣ㄧ殑鍊?     * @param num   瀵勫瓨鍣ㄥ簭鍙? num鑼冨洿涓?-64
     * @param value true or false
     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t write_bool_reg(int16_t num, bool value) ;
    /**
     * @brief 淇敼word瀵勫瓨鍣ㄧ殑鍊?     * @param num   瀵勫瓨鍣ㄥ簭鍙? num鑼冨洿涓?-32
     * @param value 瀵勫瓨鍣ㄧ殑鍊?     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t write_word_reg(int16_t num, int32_t value) ;
    /**
     * @brief 淇敼float瀵勫瓨鍣ㄧ殑鍊?     * @param num   瀵勫瓨鍣ㄥ簭鍙? num鑼冨洿涓?-32
     * @param value 瀵勫瓨鍣ㄧ殑鍊?     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t write_float_reg(int16_t num, double value) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粠褰撳墠鐘舵€? 鎸夌収鍏宠妭杩愬姩鐨勬柟寮忕Щ鍔ㄥ埌鐩爣鍏宠妭瑙掔姸鎬?     * @param joints_list 1-6鍏宠妭鐨勭洰鏍囧叧鑺傝搴? 鍗曚綅: rad
     * @param v 鍏宠妭瑙掗€熷害, 鍗曚綅: 绯荤粺璁惧畾閫熷害鐨勭櫨鍒嗘瘮%, 鍙栧€艰寖鍥?0,100]
     * @param a 鍏宠妭瑙掑姞閫熷害, 鍗曚綅: 绯荤粺璁惧畾鍔犻€熷害鐨勭櫨鍒嗘瘮%, 鍙栧€艰寖鍥?0,100]
     * @param r 铻嶅悎鍗婂緞, 鍗曚綅: 绯荤粺璁惧畾鏈€澶ц瀺鍚堝崐寰勭殑鐧惧垎姣?, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚? 鍙栧€艰寖鍥碵0,50)
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movej(const std::vector<double> & joints_list, double v, double a, double r, bool block, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粠褰撳墠鐘舵€? 鎸夌収鍏宠妭杩愬姩鐨勬柟寮忕Щ鍔ㄥ埌鐩爣鍏宠妭瑙掔姸鎬?     * @param joints_list 1-6鍏宠妭鐨勭洰鏍囧叧鑺傝搴? 鍗曚綅: rad
     * @param v 鍏宠妭瑙掗€熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param a 鍏宠妭瑙掑姞閫熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param r 铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movej2(const std::vector<double> & joints_list, double v, double a, double r, bool block, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粠褰撳墠鐘舵€? 鎸夌収鍏宠妭杩愬姩鐨勬柟寮忕Щ鍔ㄥ埌鏈鐩爣浣嶇疆
     * @param p 瀵瑰簲鏈鐨勪綅濮? 浣嶇疆鍗曚綅: m, 濮挎€佷互Rx銆丷y銆丷z琛ㄧず, 鍗曚綅: rad
     * @param v 鍏宠妭瑙掗€熷害, 鍗曚綅: 绯荤粺璁惧畾閫熷害鐨勭櫨鍒嗘瘮%, 鍙栧€艰寖鍥?0,100]
     * @param a 鍏宠妭鍔犻€熷害, 鍗曚綅: 绯荤粺璁惧畾鍔犻€熷害鐨勭櫨鍒嗘瘮%, 鍙栧€艰寖鍥?0,100]
     * @param r 铻嶅悎鍗婂緞, 鍗曚綅: 绯荤粺璁惧畾鏈€澶ц瀺鍚堝崐寰勭殑鐧惧垎姣?, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚? 鍙栧€艰寖鍥碵0,50)
     * @param q_near 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movej_pose(const std::vector<double> & p, double v, double a, double r, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粠褰撳墠鐘舵€? 鎸夌収鍏宠妭杩愬姩鐨勬柟寮忕Щ鍔ㄥ埌鏈鐩爣浣嶇疆
     * @param p 瀵瑰簲鏈鐨勪綅濮? 浣嶇疆鍗曚綅: m, 濮挎€佷互Rx銆丷y銆丷z琛ㄧず, 鍗曚綅: rad
     * @param v 鍏宠妭瑙掗€熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param a 鍏宠妭鍔犻€熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param r 铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param q_near 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movej_pose2(const std::vector<double> & p, double v, double a, double r, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷傛湯绔粠褰撳墠鐘舵€佹寜鐓х洿绾胯矾寰勭Щ鍔ㄥ埌鐩爣鐘舵€?     * @param p 瀵瑰簲鏈鐨勪綅濮? 浣嶇疆鍗曚綅: m, 濮挎€佷互Rx銆丷y銆丷z琛ㄧず, 鍗曚綅: rad
     * @param v 鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param r 铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param q_near 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movel(const std::vector<double> & p, double v, double a, double r, const std::vector<double> & q_near, const std::string& tool = "default", const std::string& wobj = "default", bool block = true, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚仛鍦嗗姬杩愬姩, 璧峰鐐逛负褰撳墠浣嶅Э鐐? 閫斿緞p1鐐? 缁堢偣涓簆2鐐?     * @param p1 鍦嗗姬杩愬姩涓棿鐐?     * @param p2 鍦嗗姬杩愬姩缁撴潫鐐?     * @param v  鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a  鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param r  铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param mode   濮挎€佹帶鍒舵ā寮? 0:濮挎€佷笌缁堢偣淇濇寔涓€鑷?1:濮挎€佷笌璧风偣淇濇寔涓€鑷?2:濮挎€佸彈鍦嗗績绾︽潫
     * @param q_near 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @param arc_rad 鍦嗗姬寮у害, 涓?鏃惰繍鍔ㄥ埌p2缁撴潫鐐? 鎸夌収鍘熷鍦嗗姬瑙勫垝, 鍏朵綑鎯呭喌鎸夌収鏁版嵁鍦嗗姬瑙掕鍒?姝ゆā寮忓Э鎬佷粎鏀寔璧风偣涓€鑷村拰鍙楀渾蹇冪害鏉?, 鍗曚綅: rad. 鍙己鐪? 榛樿涓?
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movec(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double r, int mode, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, bool def_acc = false, double arc_rad = 0) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚仛鍦嗗懆杩愬姩, 璧峰鐐逛负褰撳墠浣嶅Э鐐? 閫斿緞p1鐐瑰拰p2鐐?     * @param p1 鍦嗗懆杩愬姩缁忚繃鐐?     * @param p2 鍦嗗懆杩愬姩缁忚繃鐐?     * @param v  鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a  鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param r  铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param mode   濮挎€佹帶鍒舵ā寮?  1:濮挎€佷笌缁堢偣淇濇寔涓€鑷?  2:濮挎€佸彈鍦嗗績绾︽潫
     * @param q_near 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t move_circle(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double r, bool mode, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷傛部宸ュ叿鍧愭爣绯荤洿绾跨Щ鍔ㄤ竴涓閲?     * @param pose_offset 宸ュ叿鍧愭爣绯讳笅鐨勪綅濮垮亸绉婚噺
     * @param v 鐩寸嚎绉诲姩鐨勯€熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s, 褰搙銆亂銆亃鍧囦负0鏃? 绾块€熷害鎸夋瘮渚嬫崲绠楁垚瑙掗€熷害
     * @param a 鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param r 铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏峰潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏峰潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t tcp_move(const std::vector<double> & pose_offset, double v, double a, double r, const std::string& tool, bool block, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈哄櫒浜烘部宸ュ叿鍧愭爣绯荤洿绾跨Щ鍔ㄤ竴涓閲? 澧為噺涓簆1涓巔2鐐逛箣闂寸殑宸? 杩愬姩鐨勭洰鏍囩偣涓?褰撳墠鐐?p1^-1*p2
     * @param p1 宸ュ叿鍧愭爣绯讳笅鐨勪綅濮垮亸绉婚噺璁＄畻鐐?
     * @param p2 宸ュ叿鍧愭爣绯讳笅鐨勪綅濮垮亸绉婚噺璁＄畻鐐?
     * @param v  鐩寸嚎绉诲姩鐨勯€熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s, 褰搙銆亂銆亃鍧囦负0鏃? 绾块€熷害鎸夋瘮渚嬫崲绠楁垚瑙掗€熷害
     * @param a  鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param r  铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param tool  璁剧疆浣跨敤鐨勫伐鍏峰潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏峰潗鏍囩郴
     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t tcp_move_2p(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double r, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷傛部宸ヤ欢鍧愭爣绯荤洿绾跨Щ鍔ㄤ竴涓閲?     * @param pose_offset 宸ヤ欢鍧愭爣绯讳笅鐨勪綅濮垮亸绉婚噺
     * @param v 鐩寸嚎绉诲姩鐨勯€熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s, 褰搙銆亂銆亃鍧囦负0鏃? 绾块€熷害鎸夋瘮渚嬫崲绠楁垚瑙掗€熷害
     * @param a 鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param r 铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
     *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t wobj_move(const std::vector<double> & pose_offset, double v, double a, double r, const std::string& wobj, bool block, const OP& op = _op, bool def_acc = false);
    /**
     * @brief 鎺у埗鏈哄櫒浜烘部宸ヤ欢鍧愭爣绯荤洿绾跨Щ鍔ㄤ竴涓閲? 澧為噺涓簆1涓巔2鐐逛箣闂寸殑宸? 杩愬姩鐨勭洰鏍囩偣涓?褰撳墠鐐?p1^-1*p2
     * @param p1 宸ヤ欢鍧愭爣绯讳笅鐨勪綅濮垮亸绉婚噺璁＄畻鐐?
     * @param p2 宸ヤ欢鍧愭爣绯讳笅鐨勪綅濮垮亸绉婚噺璁＄畻鐐?
     * @param v  鐩寸嚎绉诲姩鐨勯€熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s, 褰搙銆亂銆亃鍧囦负0鏃? 绾块€熷害鎸夋瘮渚嬫崲绠楁垚瑙掗€熷害
     * @param a  鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param r  铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚?褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param tool  璁剧疆浣跨敤鐨勫伐鍏峰潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏峰潗鏍囩郴
     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
     *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t wobj_move_2p(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double r, const std::string& tool, const std::string& wobj, bool block, const OP& op = _op, bool def_acc = false);
    /**
     * @brief 鏍锋潯杩愬姩鍑芥暟, 鎺у埗鏈哄櫒浜烘寜鐓х┖闂存牱鏉¤繘琛岃繍鍔?     * @param pose_list 鍦ㄨ缃伐浠跺潗鏍囩郴涓嬬殑鏈浣嶅Э鍒楄〃,鏈€澶氫笉瓒呰繃50涓偣
     * @param v 鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t spline(const std::vector<std::vector<double> > & pose_list, double v, double a, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, double r = 0, bool def_acc = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷傛瘡涓叧鑺傛寜鐓х粰瀹氱殑閫熷害涓€鐩磋繍鍔? 鍑芥暟鎵ц鍚庝細鐩存帴杩愯鍚庣画鎸囦护.
	 *        杩愯speedj鍑芥暟鍚? 鏈烘鑷備細鎸佺画杩愬姩骞跺拷鐣ュ悗缁繍鍔ㄦ寚浠? 鐩村埌鎺ユ敹鍒皊peed_stop()鍑芥暟鍚庡仠姝?     * @param joints_list 姣忎釜鍏宠妭鐨勯€熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param a 涓诲杞寸殑鍏宠妭鍔犻€熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param time  杩愯鏃堕棿, 鍒拌揪鏃堕棿鍚庝細鍋滄杩愬姩,鍗曚綅: ms.榛樿-1琛ㄧず涓€鐩磋繍琛?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t speedj(const std::vector<double> & joints_list, double a, int32_t time, bool block) ;
    /**
     * @brief 鎺у埗鏈烘鑷傛湯绔寜鐓х粰瀹氱殑閫熷害涓€鐩磋繍鍔? 鍑芥暟鎵ц鍚庝細鐩存帴杩愯鍚庣画鎸囦护.
	 *        杩愯speedl鍑芥暟鍚? 鏈烘鑷備細鎸佺画杩愬姩骞跺拷鐣ュ悗缁繍鍔ㄦ寚浠? 鐩村埌鎺ユ敹鍒皊peed_stop()鍑芥暟鍚庡仠姝?     * @param pose_list 鏈閫熷害鍚戦噺, 鑼冨洿[0.00001, 5], 绾块€熷害鍗曚綅: m/s,瑙掗€熷害鍗曚綅: rad/s
     * @param a 鏈鐨勭嚎鎬у姞閫熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: rad/s^2
     * @param time  杩愯鏃堕棿, 鍒拌揪鏃堕棿浼氬仠姝㈣繍鍔? 鍗曚綅: ms.榛樿-1琛ㄧず涓€鐩磋繍琛?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t speedl(const std::vector<double> & pose_list, double a, int32_t time, bool block) ;
    /**
     * @brief 鍋滄speedj鍙妔peedl鍑芥暟鐨勮繍鍔?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t speed_stop(bool block) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粠褰撳墠鐘舵€? 鎸夌収鍏宠妭杩愬姩鐨勬柟寮忕Щ鍔ㄥ埌鐩爣鍏宠妭瑙掔姸鎬?杩愬姩杩囩▼涓笉鑰冭檻绗涘崱灏旂┖闂磋矾寰?     * @param joints_list 鐩爣鍏宠妭瑙掑害, 鍗曚綅: rad
     * @param v 鏈€澶у叧鑺傝閫熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param a 鏈€澶у叧鑺傚姞閫熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥? 鍙己鐪? 榛樿涓洪潪闃诲
     * @param kp 姣斾緥鍙傛暟, 榛樿鍊?00, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param kd 寰垎鍙傛暟, 榛樿鍊?5, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param smooth_vel 閫熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[1-10], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟宸蹭繚璇侀€熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樼簿搴?     * @param smooth_acc 鍔犻€熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[0-1], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟浠ヤ繚璇佸姞閫熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樿窡韪簿搴?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t servoj(const std::vector<double> & joints_list, double v, double a, bool block=false, double kp=200, double kd=25, double smooth_vel=10, double smooth_acc=1) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粠褰撳墠鐘舵€? 鎸夌収鍏宠妭杩愬姩鐨勬柟寮忕Щ鍔ㄥ埌鐩爣绗涘崱灏旂姸鎬?閫氳繃鍏宠妭绌洪棿杩愬姩
     * @param pose_list 鐩爣宸ヤ欢鍧愭爣绯讳笅鐨勬湯绔綅濮? 鍗曚綅: m, rad
     * @param v 鍏宠妭閫熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param a 鍏宠妭鍔犻€熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param q_near 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥? 鍙己鐪? 榛樿涓洪潪闃诲
     * @param kp 姣斾緥鍙傛暟, 榛樿鍊?00, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param kd 寰垎鍙傛暟, 榛樿鍊?5, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param smooth_vel 閫熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[1-10], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟宸蹭繚璇侀€熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樼簿搴?     * @param smooth_acc 鍔犻€熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[0-1], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟浠ヤ繚璇佸姞閫熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樿窡韪簿搴?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t servoj_pose(const std::vector<double> & pose_list, double v, double a, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block=false, double kp=200, double kd=25, double smooth_vel=10, double smooth_acc=1) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粠褰撳墠鐘舵€? 鎸夌収鍏宠妭杩愬姩鐨勬柟寮忕Щ鍔ㄤ竴涓閲?閫氳繃鍏宠妭绌洪棿杩愬姩
     * @param pose_offset 鐩爣宸ヤ欢鍧愭爣绯讳笅鐨勬湯绔綅濮? 鍗曚綅: m, rad
     * @param v 鍏宠妭閫熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: m/s
     * @param a 鍏宠妭鍔犻€熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: m/s^2
     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥? 榛樿鍊糵alse, 鍙己鐪?     * @param kp 姣斾緥鍙傛暟, 榛樿鍊?00, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param kd 寰垎鍙傛暟, 榛樿鍊?5, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param smooth_vel 閫熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[1-10], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟宸蹭繚璇侀€熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樼簿搴?     * @param smooth_acc 鍔犻€熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[0-1], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟浠ヤ繚璇佸姞閫熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樿窡韪簿搴?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t servo_tcp(const std::vector<double> & pose_offset, double v, double a, const std::string& tool, bool block=false, double kp=200, double kd=25, double smooth_vel=10, double smooth_acc=1) ;
    /**
     * @brief 鎺у埗鏈烘鑷傛湯绔粠褰撳墠鐘舵€佹寜鐓х洿绾胯矾寰勭Щ鍔ㄥ埌鐩爣鐘舵€?     * @param pose_list 鐩爣宸ヤ欢鍧愭爣绯讳笅鐨勬湯绔綅濮? 鍗曚綅: m, rad
     * @param v 鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥? 榛樿鍊糵alse, 鍙己鐪?     * @param kp 姣斾緥鍙傛暟, 榛樿鍊?00, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param kd 寰垎鍙傛暟, 榛樿鍊?5, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param smooth_vel 閫熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[1-10], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟宸蹭繚璇侀€熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樼簿搴?     * @param smooth_acc 鍔犻€熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[0-1], 褰撳揩閫熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂, 鎺ㄨ崘浣跨敤杈冨ぇ鍙傛暟浠ヤ繚璇佸姞閫熷害鐨勫钩婊戝害, 鍚﹀垯鍙牴鎹疄闄呴渶瑕侀檷浣庡弬鏁版彁楂樿窡韪簿搴?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
     *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t servol(const std::vector<double> & pose_list, double v, double a, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block=false, double kp=200, double kd=25, double smooth_vel=10, double smooth_acc=1) ;

    /**
     * @brief 鎺у埗鏈哄櫒浜鸿繘鍏ョ壍寮曠ず鏁欐ā寮?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t teach_mode(bool block) ;
    /**
     * @brief 鎺у埗鏈哄櫒浜洪€€鍑虹壍寮曠ず鏁欐ā寮?     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t end_teach_mode(bool block) ;
    /**
     * @brief 璇诲彇modbus鑺傜偣鐨勬暟鎹? 杩斿洖鍊间负int32_t绫诲瀷
     * @param signal_name modbus鑺傜偣鍚?     * @param offset 鍦板潃鍋忕Щ閲? 鍙己鐪? 榛樿涓?
     * @return 鑺傜偣杩斿洖鍊?     */
    int32_t modbus_read(const std::string& signal_name, int32_t offset = 0) ;
    /**
     * @brief 瀵筸odbus鑺傜偣杩涜鍐欐搷浣?     * @param signal_name modbus鑺傜偣鍚?     * @param value 鍐欏叆鐨勬暟鍊? 瀵勫瓨鍣ㄨ妭鐐瑰彇鍊间负0-65535鍐呯殑鏁存暟, 绾垮湀鑺傜偣鍙栧€间负0鎴?
     * @param offset 鍦板潃鍋忕Щ閲? 鍙己鐪? 榛樿涓?
     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t modbus_write(const std::string& signal_name, int32_t value, int32_t offset = 0) ;
    /**
     * @brief 淇敼modbus鑺傜偣鐨勫埛鏂伴鐜? 榛樿棰戠巼涓?0Hz
     * @param signal_name modbus鑺傜偣鍚?     * @param frequence 棰戠巼鍊? 鍙栧€艰寖鍥?1~100Hz
     */
    void modbus_set_frequency(const std::string& signal_name, int32_t frequence) ;
    /**
     * @brief 璇诲彇鏈哄櫒浜烘渶鏂扮殑閿欒鍒楄〃
     * @param _return 閿欒鍒楄〃
     */
    void get_last_error(std::vector<std::string> & _return) ;
    /**
     * @brief 鏍规嵁id鏌ヨ褰撳墠鐨勪换鍔＄姸鎬?     * @param id 浠诲姟鐨刬d
     * @return 浠诲姟鐨勫綋鍓嶆墽琛岀姸鎬?     */
    int32_t get_noneblock_taskstate(int32_t id) ;
    /**
     * @brief 鎻掑叆log鏃ュ織, 璁板綍杩愯闂
     * @param message 鏃ュ織鎻忚堪
     */
    void log_info(const std::string& message) ;
    /**
     * @brief 鍦ㄨ繍琛岃繃绋嬩腑浜х敓寮圭獥, 骞舵殏鍋滃綋鍓嶆墍鏈変换鍔?     * @param message 寮圭獥鎻忚堪
     */
    void log_error(const std::string& message) ;
    /**
     * @brief 鍒囨崲鏈哄櫒浜哄埌浠跨湡鎴栬€呯湡鏈烘ā寮?     * @param sim   true:浠跨湡, false:鐪熸満
     * @param block
     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t simulation(bool sim, bool block) ;
    /**
     * @brief 鑾峰彇褰撳墠鏄惁鏄豢鐪熸ā寮?     * @return true:浠跨湡, false:鐪熸満
     */
    bool get_simulation_state();
    /**
     * @brief 璁剧疆鏈哄櫒浜哄叏灞€閫熷害
     * @param val 鏈哄櫒浜哄叏灞€閫熷害, 鑼冨洿[1,100]
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t speed(double val) ;
    /**
     * @brief 鑾峰彇褰撳墠鏈哄櫒浜虹姸鎬?     * @param _return 鏈哄櫒浜虹姸鎬佷俊鎭垪琛? data[0]琛ㄧず鏈哄櫒浜虹姸鎬? data [1]琛ㄧず绋嬪簭鐘舵€? 
	 *             data [2]琛ㄧず瀹夊叏鎺у埗鍣ㄧ姸鎬? data [3]琛ㄧず鎿嶄綔妯″紡
     */
    void get_robot_state(std::vector<int8_t> & _return) ;
    /**
     * @brief 娉曞叞绗涘崱灏旀寚浠や綅缃? 鍙傝€僢ase鍧愭爣绯?     * @param _return
     */
    void get_flange_pose_cmd(std::vector<double> & _return);
    /**
     * @brief g娉曞叞绗涘崱灏旀寚浠ら€熷害, 鍙傝€僢ase鍧愭爣绯?     * @param _return
     */
    void get_flange_speed_cmd(std::vector<double> & _return);
    /**
     * @brief 娉曞叞绗涘崱灏旀寚浠ゅ姞閫熷害, 鍙傝€僢ase鍧愭爣绯?     * @param _return
     */
    void get_flange_acceleration_cmd(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傛湯绔硶鍏板湪鍩哄潗鏍囩郴涓嬬殑浣嶅Э
     * @param _return 鏈娉曞叞浣嶇疆
     */
    void get_flange_pose(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傛湯绔硶鍏板湪鍩哄潗鏍囩郴涓嬬殑閫熷害
     * @param _return 鏈娉曞叞閫熷害鍒楄〃, 鍗曚綅: m/s,rad/s
     */
    void get_flange_speed(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傛湯绔硶鍏板湪鍩哄潗鏍囩郴涓嬬殑鍔犻€熷害
     * @param _return 鏈娉曞叞鍔犻€熷害鍒楄〃, 鍗曚綅: m/s^2, rad/s^2
     */
    void get_flange_acceleration(std::vector<double> & _return) ;
    /**
     * @brief 褰撳墠鐢熸晥TCP绗涘崱灏旀寚浠や綅缃? 鍙傝€僢ase鍧愭爣绯?     * @param _return 褰撳墠鐢熸晥TCP绗涘崱灏旀寚浠や綅缃?     */
    void get_tcp_pose_command(std::vector<double> & _return);
    /**
     * @brief 褰撳墠鐢熸晥TCP绗涘崱灏旀寚浠ら€熷害, 鍙傝€僢ase鍧愭爣绯?     * @param _return 褰撳墠鐢熸晥TCP绗涘崱灏旀寚浠ら€熷害
     */
    void get_tcp_speed_command(std::vector<double> & _return);
    /**
     * @brief 褰撳墠鐢熸晥TCP绗涘崱灏旀寚浠ゅ姞閫熷害, 鍙傝€僢ase鍧愭爣绯?     * @param _return 褰撳墠鐢熸晥TCP绗涘崱灏旀寚浠ゅ姞閫熷害
     */
    void get_tcp_acceleration_command(std::vector<double> & _return);
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚伐鍏锋湯绔偣鍦ㄥ熀鍧愭爣绯讳笅鐨勪綅濮?     * @param _return 鏈浣嶅Э
     */
    void get_tcp_pose(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚伐鍏锋湯绔偣鐨勯€熷害
     * @param _return 鏈閫熷害鍒楄〃, 鍗曚綅: m/s,rad/s
     */
    void get_tcp_speed(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚伐鍏锋湯绔偣鐨勫姞閫熷害
     * @param _return 鏈鍔犻€熷害鍒楄〃, 鍗曚綅: m/s^2, rad/s^2
     */
    void get_tcp_acceleration(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鏈鐨勫姏鐭╀俊鎭?     * @param _return 鏈鍔涚煩淇℃伅, [Fx,Fy,Fz,Mx,My,Mz],鍗曚綅: N銆丯.m
     */
    void get_tcp_force(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚悇鍏宠妭鐨勮搴?     * @param _return 1-6杞村叧鑺傝搴﹀垪琛? 鍗曚綅: rad
     */
    void get_actual_joints_position(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚悇鍏宠妭鐨勮鍒掕搴?     * @param _return 1-6杞寸洰鏍囧叧鑺傝搴﹀垪琛? 鍗曚綅: rad
     */
    void get_target_joints_position(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚悇鍏宠妭瑙掗€熷害
     * @param _return 1-6杞村叧鑺傞€熷害鍒楄〃, 鍗曚綅: rad/s
     */
    void get_actual_joints_speed(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚悇鍏宠妭瑙勫垝瑙掗€熷害
     * @param _return 1-6杞寸洰鏍囧叧鑺傞€熷害鍒楄〃, 鍗曚綅: rad/s
     */
    void get_target_joints_speed(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚悇鍏宠妭瑙掑姞閫熷害
     * @param _return 1-6杞村叧鑺傚姞閫熷害鍒楄〃, 鍗曚綅: rad/s^2
     */
    void get_actual_joints_acceleration(std::vector<double> & _return) ;
    /**
     * @brief 鍙栧綋鍓嶇姸鎬佷笅鏈烘鑷傚悇鍏宠妭瑙掕鍒掑姞閫熷害
     * @param _return 1-6杞村叧鑺傚姞閫熷害鍒楄〃, 鍗曚綅: rad/s^2
     */
    void get_target_joints_acceleration(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚悇鍏宠妭鍔涚煩
     * @param _return 1-6杞村叧鑺傚姏鐭╁垪琛? 鍗曚綅: N.m
     */
    void get_actual_joints_torque(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鐘舵€佷笅鏈烘鑷傚悇鍏宠妭鐩爣鍔涚煩
     * @param _return 1-6杞村叧鑺傚姞閫熷害鍒楄〃, 鍗曚綅: rad/s^2
     */
    void get_target_joints_torque(std::vector<double> & _return) ;
    /**
     * @brief 鍋滄杞ㄨ抗璁板綍
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t stop_record_track() ;
    /**
     * @brief 寮€鍚建杩硅褰?褰撹秴杩囧厑璁歌褰曠殑杞ㄨ抗闀垮害(閽堝鍩轰簬浣嶇疆璁板綍)鎴栧厑璁歌褰曠殑鏃堕暱鏃?閽堝鍩轰簬鏃堕棿璁板綍),
     *        浼氳嚜鍔ㄥ仠姝㈡枃浠惰褰?骞朵笖鏆傚仠褰撳墠杩愯鐨勭▼搴?
	 *        鏂囦欢浼氳褰曟満鍣ㄤ汉鐨勫悇鍏宠妭寮у害鍊煎拰閫夊畾宸ュ叿銆佸伐浠跺潗鏍囩郴涓嬬殑绗涘崱灏旂┖闂翠綅濮?     * @param name 杞ㄨ抗鍚嶇О
     * @param mode 杞ㄨ抗绫诲瀷, mode=0鍩轰簬浣嶇疆璁板綍(涓庝笂涓€璁板綍鐐规墍鏈夊叧鑺傚亸绉绘€婚噺鍒拌揪5掳鏃惰褰曟柊鐐?;
	 *                       mode=1鍩轰簬鏃堕棿璁板綍(涓庝笂涓€璁板綍鐐归棿闅?50ms璁板綍鏂扮偣)
     * @param tool 宸ュ叿鍧愭爣绯诲悕绉?     * @param wobj 宸ヤ欢鍧愭爣绯诲悕绉?     * @return 褰撳墠浠诲姟鐨刬d
     */
    int32_t start_record_track(const std::string& name, int32_t mode, const std::string& tool, const std::string& wobj) ;
    /**
     * @brief 璁剧疆纰版挒妫€娴嬬瓑绾?     * @param value 0:鍏抽棴纰版挒妫€娴? 1-5:瀵瑰簲璁剧疆纰版挒妫€娴嬬瓑绾?鍒扮瓑绾?
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t collision_detect(int32_t value) ;
    /**
     * @brief 瀵硅褰曠殑杞ㄨ抗鍩轰簬鍏宠妭绌洪棿(鎴栧熀浜庣瑳鍗″皵绌洪棿)澶嶇幇
     * @param name 杞ㄨ抗鍚嶇О
     * @param value 杞ㄨ抗閫熷害, (绯荤粺璁惧畾閫熷害鐨勭櫨鍒嗘瘮%), 鍙栧€艰寖鍥?0,100]
     * @param mode 澶嶇幇鏂瑰紡, 0:鍩轰簬鍏宠妭绌洪棿, 1:鍩轰簬绗涘崱灏旂┖闂?     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t replay(const std::string& name, int32_t value, int32_t mode) ;
    /**
     * @brief 璁剧疆鎶撳彇璐熻浇.鍙互鍦ㄧ▼搴忚繍琛岃繃绋嬩腑璁剧疆鏈哄櫒浜哄綋鍓嶇殑璐熻浇(璐ㄩ噺銆佽川蹇?
     * @param value 鏈宸ュ叿鎶撳彇璐熻浇璐ㄩ噺, 璐ㄥ績, {mass,x_cog,y_cog,z_cog}, 
	 *              鐩稿浜庡伐鍏峰潗鏍囩郴, 璐ㄩ噺鑼冨洿[0, 35], 鍗曚綅: kg, m
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t set_load_data(const std::vector<double> & value) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚紑鍚湯绔姏鎺?寮€鍚湯绔姏鎺у悗鎵€鏈夎繍鍔ㄥ嚱鏁伴櫎姝ｅ父杩愬姩澶?
	 *        浼氶澶栧熀浜庡凡閰嶇疆鐨勬湯绔姏鎺у弬鏁拌繘琛屾湯绔姏鎺ц繍鍔?     * @return 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id淇℃伅
     */
    int32_t fc_start() ;
    /**
     * @brief 鎺у埗鏈烘鑷傞€€鍑烘湯绔姏鎺?     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_stop() ;
    /**
     * @brief 淇敼骞堕厤缃満鍣ㄤ汉鏈鍔涙帶鍙傛暟
     * @param direction 6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涙帶寮€鍏? 寮€涓簍rue, 鍏充负false
     * @param ref_ft 6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涙帶鍙傝€冨姏, 鑼冨洿[-1000, 1000], X/Y/Z鏂瑰悜鍗曚綅: N, 
	                 RX/RY/RZ鏂瑰悜鍗曚綅: Nm, 鏂瑰悜绗﹀彿鍙傝€冩湯绔姏鎺у弬鑰冨潗鏍囩郴鏂瑰悜
     * @param damp  6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涙帶闃诲凹, 鑼冨洿[-10000, 10000], 
	 *              X/Y/Z鏂瑰悜鍗曚綅: N/(m/s), RX/RY/RZ鏂瑰悜鍗曚綅: Nm/(掳/s)
     * @param max_vel 6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涙帶鏈€澶ц皟鏁撮€熷害, 鑼冨洿[-5, 5], X/Y/Z鏂瑰悜鍗曚綅: m/s, 
	 *                鑼冨洿[-2*PI, 2*PI], RX/RY/RZ鏂瑰悜鍗曚綅: rad/s
     * @param dead_zone 6涓瑳鍗″皵绌洪棿鏂瑰悜鏈涓庣幆澧冩帴瑙﹀姏姝诲尯, 鑼冨洿[-1000, 1000],
	 *                     X/Y/Z鏂瑰悜鍗曚綅: N, RX/RY/RZ鏂瑰悜鍗曚綅: Nm
     * @param toolname 璁剧疆浣跨敤鐨勬湯绔姏鎺у伐鍏风殑鍚嶇О, 榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ュ叿
     * @param wobjname 璁剧疆浣跨敤鐨勬湯绔姏鎺у伐浠跺潗鏍囩郴鐨勫悕绉? 榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ヤ欢鍧愭爣绯?     * @param type 鏈鍔涙帶鍙傝€冨潗鏍囩郴閫夋嫨鏍囧織浣? 0涓哄弬鑰冨伐鍏峰潗鏍囩郴, 1浣嶅弬鑰冨伐浠跺潗鏍囩郴
     * @param stiff  6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涙帶鍒氬害, 鑼冨洿[-1000, 1000],
     *              X/Y/Z鏂瑰悜鍗曚綅: N/(m), RX/RY/RZ鏂瑰悜鍗曚綅: Nm/(rad). 鍙己鐪?榛樿涓篬0,0,0,0,0,0]
     * @param mass  6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涙帶璐ㄩ噺, 鑼冨洿[0, 姝ｆ棤绌穄,
     *              X/Y/Z鏂瑰悜鍗曚綅: kg, RX/RY/RZ鏂瑰悜鍗曚綅: kg*m^2. 鍙己鐪?榛樿涓篬0,0,0,0,0,0]
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_config(const std::vector<bool> & direction, const std::vector<double> & ref_ft, const std::vector<double> & damp, const std::vector<double> & max_vel, const std::vector<double> & dead_zone, const std::string& toolname, const std::string& wobjname, int32_t type, std::vector<double> stiff = std::vector<double>(6, 0.0), const std::vector<double> mass = std::vector<double>(6, 0.0)) ;
    /**
     * @brief 鎺у埗鏈烘鑷備粎浜х敓鏈鍔涙帶杩愬姩, 涓洪樆濉炲瀷鎸囦护
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥? 榛樿涓篺alse
     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t fc_move(bool block = false) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚湪鏈鍔涙帶杩囩▼涓繘琛屽姏瀹夊叏鐩戞帶
     * @param direction 6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涘畨鍏ㄧ洃鎺у紑鍏? 寮€涓簍rue, 鍏充负false
     * @param ref_ft 6涓瑳鍗″皵绌洪棿鏂瑰悜鏈鍔涘畨鍏ㄧ洃鎺у弬鑰冨姏, X/Y/Z鏂瑰悜鍗曚綅: N, RX/RY/RZ鏂瑰悜鍗曚綅: Nm, 
	 *               鏂瑰悜绗﹀彿鍙傝€冩湯绔姏瀹夊叏鐩戞帶鍙傝€冨潗鏍囩郴鏂瑰悜
     * @param toolname 璁剧疆浣跨敤鐨勬湯绔姏瀹夊叏鐩戞帶宸ュ叿鐨勫悕绉?     * @param wobjname 璁剧疆浣跨敤鐨勬湯绔姏瀹夊叏鐩戞帶宸ヤ欢鍧愭爣绯荤殑鍚嶇О
     * @param type 鏈鍔涘畨鍏ㄧ洃鎺у弬鑰冨潗鏍囩郴閫夋嫨鏍囧織浣? 0涓哄弬鑰冨伐鍏峰潗鏍囩郴, 1浣嶅弬鑰冨伐浠跺潗鏍囩郴
     * @param force_property 鐩戞帶鍔涘睘鎬? 0涓烘湯绔礋杞藉姏鍙婂鍔? 1涓烘湯绔鍔?涓嶅惈璐熻浇),鍙己鐪? 榛樿涓?
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_guard_act(const std::vector<bool> & direction, const std::vector<double> & ref_ft, const std::string& toolname, const std::string& wobjname, int32_t type, int32_t force_property = 0) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚湪鏈鍔涙帶杩囩▼涓鐢ㄥ姏瀹夊叏鐩戞帶
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_guard_deact() ;
    /**
     * @brief 鎺у埗鏈烘鑷傛湯绔姏浼犳劅鍣ㄨ鏁拌缃负鎸囧畾鍊?     * @param direction 6涓湯绔姏浼犳劅鍣ㄨ緭鍑哄姏璁剧疆鏍囧織浣? 闇€瑕佽缃负true, 涓嶉渶瑕佽缃负false
     * @param ref_ft 6涓湯绔姏浼犳劅鍣ㄨ緭鍑哄姏璁剧疆鐩爣鍊? X/Y/Z鏂瑰悜鍗曚綅: N, RX/RY/RZ鏂瑰悜鍗曚綅: Nm
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_force_set_value(const std::vector<bool> & direction, const std::vector<double> & ref_ft) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚湪鎵цfc_start()鍑芥暟鍚庣殑鏈鍔涙帶杩囩▼涓弧瓒虫寚瀹氫綅缃垽鏂潯浠舵椂鑷姩鍋滄褰撳墠杩愬姩鍑芥暟骞惰皟杩囧悗缁繍鍔ㄥ嚱鏁? 
	 *        鐩村埌fc_stop()鍑芥暟琚墽琛屽仠姝㈡湯绔姏鎺?     * @param middle 浣嶇疆鍒ゆ柇鏉′欢缁濆鍊? X/Y/Z鏂瑰悜鍗曚綅: m, RX/RY/RZ鏂瑰悜鍗曚綅: rad
     * @param range  浣嶇疆鍒ゆ柇鏉′欢鍋忕Щ鑼冨洿澶у皬, X/Y/Z鏂瑰悜鍗曚綅: m, RX/RY/RZ鏂瑰悜鍗曚綅: rad
     * @param absolute 缁濆/澧為噺鏉′欢鍒ゆ柇鏍囧織浣? true涓虹粷瀵逛綅缃垽鏂? false涓哄閲忎綅缃垽鏂?     * @param duration 鏉′欢婊¤冻瑙﹀彂淇濇寔鏃堕棿, 鍗曚綅: ms
     * @param timeout  鏉′欢婊¤冻瑙﹀彂瓒呮椂鏃堕棿, 鍗曚綅: ms
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_wait_pos(const std::vector<double> & middle, const std::vector<double> & range, bool absolute, int32_t duration, int32_t timeout) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚湪鎵цfc_start()鍑芥暟鍚庣殑鏈鍔涙帶杩囩▼涓弧瓒虫寚瀹氶€熷害鍒ゆ柇鏉′欢鏃惰嚜鍔ㄥ仠姝㈠綋鍓嶈繍鍔ㄥ嚱鏁板苟璺宠繃鍚庣画杩愬姩鍑芥暟, 
	 *        鐩村埌fc_stop()鍑芥暟琚墽琛屽仠姝㈡湯绔姏鎺?     * @param middle 閫熷害鍒ゆ柇鏉′欢缁濆鍊? X/Y/Z鏂瑰悜鑼冨洿[-5, 5], 鍗曚綅: m/s, RX/RY/RZ鏂瑰悜鑼冨洿[-2*PI, 2*PI], 鍗曚綅: rad/s
     * @param range  閫熷害鍒ゆ柇鏉′欢鍋忕Щ鑼冨洿澶у皬, X/Y/Z鏂瑰悜鍗曚綅: m/s, RX/RY/RZ鏂瑰悜鍗曚綅: rad/s
     * @param absolute 缁濆/澧為噺鏉′欢鍒ゆ柇鏍囧織浣? true涓虹粷瀵归€熷害鍒ゆ柇, false涓哄閲忛€熷害鍒ゆ柇
     * @param duration 鏉′欢婊¤冻瑙﹀彂淇濇寔鏃堕棿, 鍗曚綅: ms
     * @param timeout  鏉′欢婊¤冻瑙﹀彂瓒呮椂鏃堕棿, 鍗曚綅: ms
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_wait_vel(const std::vector<double> & middle, const std::vector<double> & range, bool absolute, int32_t duration, int32_t timeout) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚湪鎵цfc_start()鍑芥暟鍚庣殑鏈鍔涙帶杩囩▼涓弧瓒虫寚瀹氬姏鍒ゆ柇鏉′欢鏃惰嚜鍔ㄥ仠姝㈠綋鍓嶈繍鍔ㄥ嚱鏁板苟璺宠繃鍚庣画杩愬姩鍑芥暟, 
	 *        鐩村埌fc_stop()鍑芥暟琚墽琛屽仠姝㈡湯绔姏鎺?     * @param middle 鍔涘垽鏂潯浠剁粷瀵瑰€? 鑼冨洿[-1000, 1000], X/Y/Z鏂瑰悜鍗曚綅: N, RX/RY/RZ鏂瑰悜鍗曚綅: Nm
     * @param range  鍔涘垽鏂潯浠跺亸绉昏寖鍥村ぇ灏? X/Y/Z鏂瑰悜鍗曚綅: N, RX/RY/RZ鏂瑰悜鍗曚綅: Nm
     * @param absolute 缁濆/澧為噺鏉′欢鍒ゆ柇鏍囧織浣? true涓虹粷瀵瑰姏鍒ゆ柇, false涓哄閲忓姏鍒ゆ柇
     * @param duration 鏉′欢婊¤冻瑙﹀彂淇濇寔鏃堕棿, 鍗曚綅: ms
     * @param timeout  鏉′欢婊¤冻瑙﹀彂瓒呮椂鏃堕棿, 鍗曚綅: ms
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_wait_ft(const std::vector<double> & middle, const std::vector<double> & range, bool absolute, int32_t duration, int32_t timeout) ;
    /**
     * @brief 鎺у埗鏈烘鑷傚湪鎵цfc_start()鍑芥暟鍚庣殑鏈鍔涙帶杩囩▼涓綅缃潯浠跺垽鏂€侀€熷害鏉′欢鍒ゆ柇涓庡姏鏉′欢鍒ゆ柇闂寸殑閫昏緫鍏崇郴.涓嶉厤缃椂榛樿涓変釜鏉′欢鍒ゆ柇閮界鐢?     * @param value 涓夌淮鏁村舰鍒楄〃, 0浠ｈ〃涓嶅惎鐢? 1浠ｈ〃涓庨€昏緫, 2浠ｈ〃鎴栭€昏緫.渚嬪寮€鍚綅缃潯浠跺垽鏂? 绂佺敤閫熷害鏉′欢鍒ゆ柇, 寮€鍚姏鏉′欢鍒ゆ柇, 骞朵笖浣嶇疆涓庡姏鐨勫叧绯讳负鎴? 鍒欒緭鍏1,0,2]
     * @return 褰撳墠浠诲姟鐨刬d淇℃伅
     */
    int32_t fc_wait_logic(const std::vector<int32_t> & value) ;
    /**
     * @brief 鑾峰彇褰撳墠鏈哄櫒浜烘湯绔紶鎰熷櫒鐨勫弽棣堣鏁?     * @param _return 6鑷敱搴︽湯绔姏璇绘暟, X/Y/Z鏂瑰悜鍗曚綅: N, RX/RY/RZ鏂瑰悜鍗曚綅: Nm
     */
    void fc_get_ft(std::vector<double> & _return) ;
    /**
     * @brief 鑾峰彇褰撳墠鏈哄櫒浜烘湯绔姏鎺у姛鑳藉惎鐢ㄧ姸鎬?     * @return 鏈哄櫒浜烘湯绔姏鎺у惎鐢ㄨ繑鍥瀟rue, 鏈惎鐢ㄨ繑鍥瀎alse
     */
    bool fc_mode_is_active() ;
    /**
     * @brief 鎺у埗鏈烘鑷傚紑鍚€熷害浼樺寲鍔熻兘.寮€鍚鍔熻兘鍚? 鍦ㄦ弧瓒崇郴缁熺害鏉熷墠鎻愪笅,
	 *        鏈烘鑷備互灏藉彲鑳介珮鐨勯€熷害璺熻釜璺緞
     * @return 褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t enable_speed_optimization();
    /**
     * @brief 鎺у埗鏈烘鑷傞€€鍑洪€熷害浼樺寲
     * @return 褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t disable_speed_optimization();
    /**
     * @brief 琚簾寮?     * @param name
     * @param value
     * @return
     */
    int32_t set_system_value_bool(const std::string& name, bool value);
    /**
     * @brief 琚簾寮?     * @param name
     * @param value
     * @return
     */
    int32_t set_system_value_double(const std::string& name, double value);
    /**
     * @brief 琚簾寮?     * @param name
     * @param value
     * @return
     */
    int32_t set_system_value_str(const std::string& name, const std::string& value);
    /**
     * @brief 琚簾寮?     * @param name
     * @param value
     * @return
     */
    int32_t set_system_value_list(const std::string& name, const std::vector<double> & value);
    /**
     * @brief 琚簾寮?     * @param name
     * @return
     */
    bool get_system_value_bool(const std::string& name);
    /**
     * @brief 琚簾寮?     * @param name
     * @return
     */
    double get_system_value_double(const std::string& name);
    /**
     * @brief 琚簾寮?     * @param _return
     * @param name
     */
    void get_system_value_str(std::string& _return, const std::string& name);
    /**
     * @brief 琚簾寮?     * @param _return
     * @param name
     */
    void get_system_value_list(std::vector<double> & _return, const std::string& name);
    /**
     * @brief 灏嗕竴缁刾oints鐐逛綅淇℃伅杈撳叆鍒版満鍣ㄤ汉鎺у埗鍣ㄤ腑鐨勮建杩规睜
     * @param track 涓€缁刾oints鐐逛綅淇℃伅.姣忎釜point浠?涓猟ouble绫诲瀷鏁版嵁鏋勬垚
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t trackEnqueue(const std::vector<std::vector<double> > & track, bool block);
    /**
     * @brief 灏嗘満鍣ㄤ汉鎺у埗鍣ㄤ腑鐨勮建杩规睜娓呯┖
     * @return 褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t trackClearQueue();
    /**
     * @brief 鑾峰彇鏈哄櫒浜烘帶鍒跺櫒涓殑褰撳墠杞ㄨ抗姹犲ぇ灏?     * @return 褰撳墠杞ㄨ抗姹犲ぇ灏?     */
    int32_t getQueueSize();
    /**
     * @brief 鎵ц鏃? 鏈哄櫒浜虹殑鍚勫叧鑺傚皢椤哄簭鍒拌揪杞ㄨ抗姹犱腑鐨勭偣浣嶅€肩洿鍒拌建杩规睜涓棤鏂扮殑鐐逛綅.
     *        鎵ц杩囩▼涓? 涓诲鍏宠妭(鍏宠妭浣嶇疆鍙樺寲鏈€澶х殑鍏宠妭)灏嗕互speed涓巃cc瑙勫垝杩愬姩, 鍏朵粬鍏宠妭鎸夋瘮渚嬬缉鏀?
     *        娉?濡傛灉宸茬粡寮€濮嬫墽琛屽仠姝㈣鍒? 灏嗕笉鍐嶉噸鏂拌幏鍙栬建杩规睜涓殑鏁版嵁, 鐩村埌瀹屾垚鍋滄.
     *            鍋滄鍚庡鏋滆建杩规睜涓湁鏂扮殑鐐逛綅, 灏嗛噸鏂版墽琛岃窡闅?涓轰繚璇佽繍鍔ㄨ繛缁€? 寤鸿鑷冲皯淇濊瘉杞ㄨ抗姹犱腑鏈?0涓暟鎹?     * @param speed 鏈€澶у叧鑺傞€熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param acc   鏈€澶у叧鑺傚姞閫熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t trackJointMotion(double speed, double acc, bool block);
    /**
     * @brief 鎵ц鏃? 鏈哄櫒浜虹殑宸ュ叿鏈tool灏嗛『搴忓埌杈捐建杩规睜涓殑鐐逛綅鍊肩洿鍒拌建杩规睜涓棤鏂扮殑鐐逛綅.
     *        鎵ц杩囩▼涓? 宸ュ叿鏈tool灏嗕互speed涓巃cc鍦ㄥ伐浠跺潗鏍囩郴wobj涓嬭鍒掕繍鍔?
     *        娉?濡傛灉宸茬粡寮€濮嬫墽琛屽仠姝㈣鍒? 灏嗕笉鍐嶉噸鏂拌幏鍙栬建杩规睜涓殑鏁版嵁, 鐩村埌瀹屾垚鍋滄.
                  鍋滄鍚庡鏋滆建杩规睜涓湁鏂扮殑鐐逛綅, 灏嗛噸鏂版墽琛岃窡闅?涓轰繚璇佽繍鍔ㄨ繛缁€? 寤鸿鑷冲皯淇濊瘉杞ㄨ抗姹犱腑鏈?0涓暟鎹?     * @param speed 鏈€澶ф湯绔€熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param acc   鏈€澶ф湯绔姞閫熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param tool  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖瀛楃涓叉椂榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ヤ欢鍧愭爣绯?     * @param wobj  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О,涓虹┖瀛楃涓叉椂榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ュ叿
     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t trackCartMotion(double speed, double acc, bool block, const std::string& tool, const std::string& wobj);
    /**
     * @brief 纭繚鏈哄櫒浜鸿繙绋嬭繛鎺ユ柇寮€鏃? 鏈哄櫒浜鸿嚜鍔ㄤ骇鐢熶竴鏉top鎸囦护浠ュ仠姝㈠綋鍓嶈繍鍔?浣跨敤璇ュ嚱鏁伴渶瑕佸崟鐙垱寤轰竴涓嚎绋嬪懆鏈熸€ц皟鐢?     * @param time 蹇冭烦寤舵椂鏃堕棿, 鍗曚綅: ms
     */
    void rpc_heartbeat(int32_t time=1000);
    /**
     * @brief 閫氳繃鍙傛暟鎴栬€呯粨鏉熺偣涓ょ璁剧疆鏂瑰紡, 鍦ㄧ瑳鍗″皵绌洪棿鍋氳灪鏃嬭建杩硅繍鍔?     * @param p1   铻烘棆绾夸腑蹇冪偣浣嶅Э
     * @param p2   铻烘棆绾跨殑鐩爣鐐逛綅濮? 鍙傛暟璁剧疆妯″紡鏃朵笉鍙傝€冩鍙傛暟
     * @param rev  鎬绘棆杞湀鏁? rev < 0, 琛ㄧず椤烘椂閽堟棆杞?rev > 0, 琛ㄧず閫嗘椂閽堟棆杞?     * @param len  杞村悜绉诲姩璺濈, 姝ｈ礋鍙烽伒寰彸鎵嬪畾鍒? 缁撴潫鐐硅缃ā寮忔椂涓嶅弬鑰冩鍙傛暟, 鍗曚綅: m
     * @param r    鐩爣鐐瑰崐寰? 缁撴潫鐐硅缃ā寮忔椂涓嶅弬鑰冩鍙傛暟, 鍗曚綅: m
     * @param mode 铻烘棆绾跨ず鏁欐ā寮? 0:鍙傛暟璁剧疆, 1:缁撴潫鐐硅缃?     * @param v    鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a    鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param q_near 鐩爣鐐逛綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 鍗曚綅: rad
     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖瀛楃涓叉椂榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ュ叿
     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block  鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op     璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑,鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t move_spiral(const std::vector<double> & p1, const std::vector<double> & p2, double rev, double len, double r, int32_t mode, double v, double a, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, bool def_acc = false);
    /**
     * @brief 鎺у埗鏈烘鑷傚紑鍚姞閫熷害浼樺寲鍔熻兘.寮€鍚鍔熻兘鍚? 绯荤粺浼氭牴鎹満鍣ㄤ汉鍔ㄥ姏瀛︽ā鍨嬨€佺數鍔熺巼妯″瀷璁＄畻寰楀埌鏈€浼樺姞閫熷害澶у皬,
     *        鍦ㄦ弧瓒抽€熷害绾︽潫鍓嶆彁涓? 鏈烘鑷備互灏藉彲鑳介珮鐨勫姞閫熷害杩涜瑙勫垝.褰撻€熷害浼樺寲鍚屾椂鎵撳紑鍚? 璇ュ嚱鏁颁笉璧蜂綔鐢?     * @return 褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t enable_acc_optimization();
    /**
     * @brief 鎺у埗鏈烘鑷傞€€鍑哄姞閫熷害浼樺寲
     * @return 褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t disable_acc_optimization();
    /**
     * @brief 璁剧疆鎺у埗鏌滀笂鐨勬ā鎷熺數鍘嬭緭鍑?     * @param num   鎺у埗鏌滀笂鐨勬ā鎷熺數鍘嬮€氶亾搴忓彿, 鑼冨洿浠?-4
     * @param value 璁剧疆鐨勬ā鎷熺數鍘嬪€?     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t set_standard_analog_voltage_out(int16_t num, double value, bool block);
    /**
     * @brief 璁剧疆鎺у埗鏌滀笂鐨勬ā鎷熺數娴佽緭鍑?     * @param num   鎺у埗鏌滀笂鐨勬ā鎷熺數娴侀€氶亾搴忓彿, 鑼冨洿浠?-4
     * @param value 璁剧疆鐨勬ā鎷熺數娴佸€?     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t set_standard_analog_current_out(int16_t num, double value, bool block);
    /**
     * @brief 璁剧疆485鐨勬尝鐗圭巼
     * @param value 娉㈢壒鐜?     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t set_baudrate_485(int32_t value, bool block);
    /**
     * @brief 璁剧疆CAN鐨勬尝鐗圭巼
     * @param value 娉㈢壒鐜?     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return  闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t set_baudrate_can(int32_t value, bool block);
    /**
     * @brief set_analog_output_mode
     * @param num
     * @param mode
     * @param block
     * @return
     */
    int32_t set_analog_output_mode(int16_t num, int32_t mode, bool block);
    /**
     * @brief 鍒ゆ柇鏈哄櫒浜烘槸鍚﹀湪杩愬姩
     * @return True:鏈哄櫒浜哄湪杩愬姩, False:鏈哄櫒浜烘病鏈夎繍鍔?     */
    bool robotmoving();
    /**
     * @brief 瀵瑰绾垮湀杩涜鍐欐搷浣?     * @param name modbus鑺傜偣鍚?     * @param offset 鍦板潃鍋忕Щ閲?     * @param len 闇€瑕佸啓鍏ユ暟鎹殑绾垮湀闀垮害
     * @param byte_list 闇€瑕佸啓鍏ョ殑鏁版嵁
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t modbus_write_multiple_coils(const std::string& name, int32_t offset, int32_t len, const std::vector<int8_t> & byte_list);
    /**
     * @brief 瀵瑰瀵勫瓨鍣ㄨ繘琛屽啓鎿嶄綔
     * @param name modbus鑺傜偣鍚?     * @param offset 鍦板潃鍋忕Щ閲?     * @param len 闇€瑕佸啓鍏ユ暟鎹殑瀵勫瓨鍣ㄩ暱搴?     * @param word_list 闇€瑕佸啓鍏ョ殑鏁版嵁
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t modbus_write_multiple_regs(const std::string& name, int32_t offset, int32_t len, const std::vector<int16_t> & word_list);
    /**
     * @brief 瀵瑰绾垮湀杩涜璇绘搷浣?     * @param name modbus鑺傜偣鍚?     * @param offset 鍦板潃鍋忕Щ閲?     * @param len 绾垮湀鐨勯暱搴?     * @return 绾垮湀鐨勫€?     */
    std::vector<int8_t> modbus_read_multiple_coils(const std::string& name, const int32_t offset, const int32_t len);
    /**
     * @brief 瀵瑰瀵勫瓨鍣ㄨ繘琛岃鎿嶄綔
     * @param name modbus鑺傜偣鍚?     * @param offset 鍦板潃鍋忕Щ閲?     * @param len 瀵勫瓨鍣ㄧ殑闀垮害
     * @return 瀵勫瓨鍣ㄧ殑鍊?     */
    std::vector<int16_t> modbus_read_multiple_regs(const std::string& name, const int32_t offset, const int32_t len);
    /**
     * @brief 鑾峰彇褰撳墠宸ョ▼鐨勮矾寰?     * @param project_path 褰撳墠宸ョ▼璺緞
     */
    void get_current_project(std::string& project_path);
    /**
     * @brief 鑾峰彇鎸囧畾璺緞涓嬬殑鏂囦欢鍒楄〃
     * @param fileslist 鏂囦欢鍒楄〃鍜岀被鍨?0:鏂囦欢澶?1:鏂囦欢
     * @param path 褰撳墠宸ョ▼璺緞
     */
    void get_files_list(std::map<std::string, int32_t> & fileslist, const std::string& path);
    /**
     * @brief 鑾峰彇褰撳墠RPC搴撶殑鐗堟湰鍙?     * @return 褰撳墠RPC搴撶殑鐗堟湰鍙?     */
    std::string get_version();
    /**
     * @brief 鑾峰彇鏈哄櫒浜哄綋鍓嶇殑浣嶅Э绛変俊鎭?     * @param status 鏈哄櫒浜轰綅濮跨瓑淇℃伅
     */
    void getRobotStatus(RobotStatusList& status);
    /**
     * @brief 鑾峰彇鏈哄櫒浜哄綋鍓岻O鍜屽瘎瀛樺櫒淇℃伅
     * @param status 褰撳墠IO鍜屽瘎瀛樺櫒淇℃伅
     */
    void getRobotIOStatus(IOStatusList& status);
    /**
     * @brief 浠绘剰宸ュ叿鍧愭爣绯诲弬鑰冧换鎰忓伐浠跺潗鏍囩郴绗涘崱灏旀寚浠や綅缃?     * @param _return 绗涘崱灏旀寚浠や綅缃?     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     * @param wobj 宸ヤ欢鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     */
    void get_tcp_pose_command_coord(std::vector<double> & _return, const std::string& tool, const std::string& wobj);
    /**
     * @brief 浠绘剰宸ュ叿鍧愭爣绯诲弬鑰冧换鎰忓伐浠跺潗鏍囩郴绗涘崱灏旀寚浠ら€熷害
     * @param _return 绗涘崱灏旀寚浠ら€熷害
     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     * @param wobj 宸ヤ欢鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     */
    void get_tcp_speed_command_coord(std::vector<double> & _return, const std::string& tool, const std::string& wobj);
    /**
     * @brief 浠绘剰宸ュ叿鍧愭爣绯诲弬鑰冧换鎰忓伐浠跺潗鏍囩郴绗涘崱灏旀寚浠ゅ姞閫熷害
     * @param _return 绗涘崱灏旀寚浠ゅ姞閫熷害
     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     * @param wobj 宸ヤ欢鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     */
    void get_tcp_acceleration_command_coord(std::vector<double> & _return, const std::string& tool, const std::string& wobj);
    /**
     * @brief 鑾峰彇鏈娉曞叞鍦ㄥ伐鍏峰潗鏍囩郴鍜屽伐浠跺潗鏍囩郴涓嬬殑浣嶅Э
     * @param _return 鏈娉曞叞鐨勪綅濮?     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     * @param wobj 宸ヤ欢鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     */
    void get_tcp_pose_coord(std::vector<double> & _return, const std::string& tool, const std::string& wobj);
    /**
     * @brief 浠绘剰宸ュ叿鍧愭爣绯诲弬鑰冧换鎰忓伐浠跺潗鏍囩郴绗涘崱灏斿疄闄呴€熷害
     * @param _return 绗涘崱灏斿疄闄呴€熷害
     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     * @param wobj 宸ヤ欢鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     */
    void get_tcp_speed_coord(std::vector<double> & _return, const std::string& tool, const std::string& wobj);
    /**
     * @brief 浠绘剰宸ュ叿鍧愭爣绯诲弬鑰冧换鎰忓伐浠跺潗鏍囩郴绗涘崱灏斿疄闄呭姞閫熷害
     * @param _return 绗涘崱灏斿疄闄呭姞閫熷害
     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     * @param wobj 宸ヤ欢鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     */
    void get_tcp_acceleration_coord(std::vector<double> & _return, const std::string& tool, const std::string& wobj);
    /**
     * @brief 鑾峰彇鏈烘鑷傚伐鍏锋湯绔湪宸ュ叿鍧愭爣绯讳笅鐨勫姏鐭╀俊鎭?     * @param _return 鏈鍔涚煩淇℃伅, [Fx,Fy,Fz,Mx,My,Mz],鍗曚綅: N銆丯.m
     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 榛樿涓哄綋鍓嶄娇鐢ㄧ殑鍧愭爣绯?     */
    void get_tcp_force_tool(std::vector<double> & _return, const std::string& tool);
    /**
     * @brief 淇敼浼烘湇鍙傛暟
     * @param axis_num 鍏宠妭绱㈠紩鍙?     * @param id       鍙傛暟鐨処D鍙?     * @param value    瑕佽缃殑鍊?     * @param qfmt     瑕佽缃殑qfmt鍊?     * @param block    鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t set_servo_config(int32_t axis_num, int32_t id, int32_t value,int32_t qfmt, bool block);
    /**
     * @brief 灏嗕己鏈嶅弬鏁板簲鐢ㄥ埌瀹為檯鎺у埗
     * @param axis_num 鍏宠妭绱㈠紩鍙?     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t apply_servo_config(int32_t axis_num, bool block);
    /**
     * @brief 鑾峰彇鐢垫満鏋佸鏁?     * @param _return 鐢垫満鏋佸鏁?     */
    void get_motor_pole_pair_number(std::vector<int16_t> & _return);
    /**
     * @brief 鑾峰彇鏈哄櫒浜鸿酱鐢垫満瀹氬瓙鎻掓Ы缂栧彿
     * @param _return 杞寸數鏈哄畾瀛愭彃妲界紪鍙?     */
    void get_motor_stator_slots(std::vector<int16_t> & _return);
    /**
     * @brief 鑾峰彇鏈哄櫒浜鸿酱鍑忛€熷櫒姣旂巼
     * @param _return 杞村噺閫熷櫒姣旂巼
     */
    void get_axis_ratio(std::vector<int16_t> & _return);
    /**
     * @brief 閲嶇疆纰版挒妫€娴嬭鍛?     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t collision_detection_reset();
    /**
     * @brief 淇敼搴曞眰浼烘湇閰嶇疆鏂囦欢鐨勫弬鏁?     * @param axis_num 鍏宠妭绱㈠紩鍙?     * @param id       鍙傛暟鐨処D鍙?     * @param name     鍙傛暟鐨勫悕绉?     * @param value    瑕佽缃殑鍊?     * @param qfmt     瑕佽缃殑qfmt鍊?     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t set_servo_file_params(int32_t axis_num, int32_t id, const std::string& name, double value, double qfmt);
    /**
     * @brief 鎺у埗鏈烘鑷傚湪鍏宠妭鎴栬€呯瑳鍗″皵绌洪棿鍋氱偣鍔?     * @param param Jog杩愬姩鐨勭浉鍏冲弬鏁? 鍙傝€僊oveJogTaskParams
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t move_jog(const MoveJogTaskParams& param, bool block);
    /**
     * @brief 缁撴潫鏈烘鑷傜殑鍏宠妭鎴栬€呯瑳鍗″皵Jog
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t stop_manual_move(bool block);
    /**
     * @brief 鑾峰彇鏈哄櫒浜烘帶鍒跺櫒鐨勮蒋浠剁増鏈彿
     * @param _return 鏈哄櫒浜烘帶鍒跺櫒鐨勮蒋浠剁増鏈彿
     */
    void get_robot_version(std::string& _return);
    /**
     * @brief 鍚敤鎴栫鐢ㄧず鏁欏櫒鐨勭墿鐞嗘寜閿?     * @param enable true:鍚姩绀烘暀鍣ㄧ墿鐞嗘寜閿? false:绂佺敤绀烘暀鍣ㄧ墿鐞嗘寜閿?     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t set_teach_pendant(bool enable);
    /**
     * @brief 鑾峰彇绀烘暀閫熷害鐨勭櫨鍒嗘瘮
     * @return 绀烘暀閫熷害鐨勭櫨鍒嗘瘮
     */
    int32_t get_teach_speed();
    /**
     * @brief 鑾峰彇鍏ㄥ眬閫熷害鐨勭櫨鍒嗘瘮
     * @return 鍏ㄥ眬閫熷害鐨勭櫨鍒嗘瘮
     */
    int32_t get_global_speed();
    /**
     * @brief 璁剧疆绀烘暀閫熷害鐨勭櫨鍒嗘瘮
     * @param v 绀烘暀閫熷害鐨勭櫨鍒嗘瘮, 鑼冨洿[1,100]
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t set_teach_speed(int32_t v);
    /**
     * @brief 璁剧疆澶嶅悎杩愬姩鐨勭浉鍏冲弬鏁?     * @param type 澶嶅悎杩愬姩绫诲瀷.1:骞抽潰涓夎褰㈣建杩? 2:骞抽潰姝ｆ棆杞ㄨ抗,
     *                           3:骞抽潰鍦嗗舰杞ㄨ抗, 4:骞抽潰姊舰杞ㄨ抗, 5:骞抽潰8瀛楀舰杞ㄨ抗, 6:鑷畾涔夎建杩? 7:鏈堢墮褰㈣建杩? 8:閽熸憜褰㈣建杩?     * @param ref_plane  鍙傝€冨钩闈? 0:宸ュ叿XOY, 1:宸ュ叿XOZ
     * @param fq 棰戠巼, 鍗曚綅: Hz
     * @param amp 鎸箙, 鍗曚綅: m; 褰撹繍鍔ㄧ被鍨嬫槸閽熸憜鏃? 璇ュ弬鏁版槸鎽嗗姩瑙? 鍗曚綅:rad
     * @param el_offset 浠拌鍋忕Щ, 鍗曚綅: m
     * @param az_offset 鏂瑰悜瑙掑亸绉? 鍗曚綅: m
     * @param up_height 涓績闅嗚捣楂樺害, 鍗曚綅: m
     * @param time 宸﹀彸鍋滅暀鏃堕棿
     * @param path_dwell 涓昏矾寰勫悓姝ュ仠鐣? 鍙己鐪? 榛樿鍙傛暟鏄痜alse
     * @param pendulum_height 閽熸憜楂樺害, 鍗曚綅: m, 鍙己鐪? 榛樿鍙傛暟鏄?
     * @param op_list 浜岀淮鐨凮P鍙傛暟鍒楄〃, 鍙己鐪? 榛樿鍙傛暟鏄┖vector
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t combine_motion_config(int32_t type, int32_t ref_plane, double fq, double amp, double el_offset, double az_offset, double up_height, const std::vector<int32_t> & time, bool path_dwell = false, double pendulum_height = 0, const std::vector<OP> & op_list = {});
    /**
     * @brief 寮€鍚鍚堣繍鍔?     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t enable_combine_motion();
    /**
     * @brief 缁撴潫澶嶅悎杩愬姩
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t disable_combine_motion();
    /**
     * @brief 寮€鍚満姊拌噦濂囧紓鐐硅閬垮姛鑳?     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t enable_singularity_control();
    /**
     * @brief 鍏抽棴鏈烘鑷傚寮傜偣瑙勯伩鍔熻兘
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t disable_singularity_control();
    /**
     * @brief 寮€鍚湯绔渿鍔ㄦ姂鍒跺姛鑳?     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t enable_vibration_control();
    /**
     * @brief 鍏抽棴鏈闇囧姩鎶戝埗鍔熻兘
     * @return 浠诲姟缁撴潫鏃剁姸鎬?     */
    int32_t disable_vibration_control();
    /**
     * @brief 鎺у埗鍗曚釜鎴栧涓閮ㄨ酱绉诲姩
     * @param scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @param epose 鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮)鍒楄〃,
	 *              璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param v     澶栭儴杞存渶澶ц鍒掗€熷害鍒楄〃, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op    璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑(璺濈瑙﹀彂鏃犳晥),鍙己鐪佸弬鏁?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t move_eaxis(std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP& op = _op);
    /**
     * @brief 鎺у埗鍗曚釜鎴栧涓閮ㄨ酱鍜屾満鍣ㄤ汉鑱斿姩, 涓旀満鍣ㄤ汉鎵ц鍏宠妭杩愬姩
     * @param joints_list 鐩爣鍏宠妭浣嶇疆, 鍗曚綅: rad
     * @param v 鍏宠妭瑙掗€熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param a 鍏宠妭鍔犻€熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param rad  铻嶅悎鍗婂緞, 鍗曚綅: m
     * @param scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @param epose 鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮)鍒楄〃,
	 *              璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param eaxis_v 澶栭儴杞存渶澶ц鍒掗€熷害鍒楄〃, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block   鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op      璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑(璺濈瑙﹀彂鏃犳晥), 鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movej2_eaxis(const std::vector<double> & joints_list, double v, double a, double rad, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP& op = _op, bool def_acc = false);
    /**
     * @brief 鎺у埗鍗曚釜鎴栧涓閮ㄨ酱鍜屾満鍣ㄤ汉鑱斿姩, 涓旀満鍣ㄤ汉浠庡綋鍓嶇姸鎬佹寜鐓у叧鑺傝繍鍔ㄧ殑鏂瑰紡绉诲姩鍒版湯绔洰鏍囦綅缃?     * @param p 瀵瑰簲鏈鐨勪綅濮? 浣嶇疆鍗曚綅: m, 濮挎€佷互Rx銆丷y銆丷z琛ㄧず, 鑼冨洿[-2*PI, 2*PI], 鍗曚綅: rad
     * @param v 鍏宠妭瑙掗€熷害, 鑼冨洿[0.01*PI/180, 1.25*PI], 鍗曚綅: rad/s
     * @param a 鍏宠妭鍔犻€熷害, 鑼冨洿[0.01*PI/180, 12.5*PI], 鍗曚綅: rad/s^2
     * @param rad 铻嶅悎鍗婂緞, 鍗曚綅: m
     * @param qnear 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @param epose 鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮)鍒楄〃, 璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param eaxis_v 澶栭儴杞存渶澶ц鍒掗€熷害鍒楄〃, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑(璺濈瑙﹀彂鏃犳晥),鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movej2_pose_eaxis(const std::vector<double> & p, double v, double a, double rad, const std::vector<double> & qnear, const std::string& tool, const std::string& wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP& op = _op, bool def_acc = false);
    /**
     * @brief 鎺у埗鍗曚釜鎴栧涓閮ㄨ酱鍜屾満鍣ㄤ汉鑱斿姩, 涓旀満鍣ㄤ汉浠庡綋鍓嶇姸鎬佹寜鐓х洿绾胯矾寰勭Щ鍔ㄥ埌鐩爣鐘舵€?     * @param p 瀵瑰簲鏈鐨勪綅濮? 浣嶇疆鍗曚綅: m, 濮挎€佷互Rx銆丷y銆丷z琛ㄧず, 鑼冨洿[-2*PI, 2*PI], 鍗曚綅: rad
     * @param v 鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param rad 铻嶅悎鍗婂緞, 鍗曚綅: m
     * @param qnear 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @param epose 鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮)鍒楄〃, 璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param eaxis_v 澶栭儴杞存渶澶ц鍒掗€熷害鍒楄〃, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑(璺濈瑙﹀彂鏃犳晥),鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movel_eaxis(const std::vector<double> & p, double v, double a, double rad, const std::vector<double> & qnear, const std::string& tool, const std::string& wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP& op = _op, bool def_acc = false);
    /**
     * @brief 鎺у埗鍗曚釜鎴栧涓閮ㄨ酱鍜屾満鍣ㄤ汉鑱斿姩, 涓旀満鍣ㄤ汉鍋氬渾寮ц繍鍔? 璧峰鐐逛负褰撳墠浣嶅Э鐐? 閫斿緞p1鐐? 缁堢偣涓簆2鐐?     * @param p1 鍦嗗姬杩愬姩涓棿鐐逛綅濮?     * @param p2 鍦嗗姬杩愬姩缁撴潫鐐逛綅濮?     * @param v 鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param rad 铻嶅悎鍗婂緞, 鍗曚綅: m
     * @param qnear 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @param epose 鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮)鍒楄〃, 璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param eaxis_v 澶栭儴杞存渶澶ц鍒掗€熷害鍒楄〃, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑(璺濈瑙﹀彂鏃犳晥),鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @param mode  濮挎€佹帶鍒舵ā寮? 0:濮挎€佷笌缁堢偣淇濇寔涓€鑷?1:濮挎€佷笌璧风偣淇濇寔涓€鑷?2:濮挎€佸彈鍦嗗績绾︽潫, 鍙己鐪佸弬鏁? 榛樿鏄?
     * @param arc_rad 鍦嗗姬寮у害, 涓?鏃惰繍鍔ㄥ埌p2缁撴潫鐐? 鎸夌収鍘熷鍦嗗姬瑙勫垝, 鍏朵綑鎯呭喌鎸夌収鏁版嵁鍦嗗姬瑙掕鍒?姝ゆā寮忓Э鎬佷粎鏀寔璧风偣涓€鑷村拰鍙楀渾蹇冪害鏉?, 鍗曚綅: rad. 鍙己鐪? 榛樿涓?
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
	 *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t movec_eaxis(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double rad, const std::vector<double> & qnear,
                        const std::string& tool, const std::string& wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v,
                        bool block, const OP& op = _op, bool def_acc = false, int32_t mode = 0, double arc_rad = 0);
    /**
     * @brief 鎺у埗鍗曚釜鎴栧涓閮ㄨ酱鍜屾満鍣ㄤ汉鑱斿姩, 涓旀満鍣ㄤ汉鍋氬渾鍛ㄨ繍鍔? 璧峰鐐逛负褰撳墠浣嶅Э鐐? 閫斿緞p1鐐瑰拰p2鐐?     * @param p1 鍦嗗懆杩愬姩缁忚繃鐐?     * @param p2 鍦嗗懆杩愬姩缁忚繃鐐?     * @param v 鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param rad 铻嶅悎鍗婂緞, 鍗曚綅: m
     * @param mode  濮挎€佹帶鍒舵ā寮? 0:濮挎€佷笌缁堢偣淇濇寔涓€鑷?1:濮挎€佷笌璧风偣淇濇寔涓€鑷?2:濮挎€佸彈鍦嗗績绾︽潫
     * @param qnear 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @param epose 鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮)鍒楄〃, 璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param eaxis_v 澶栭儴杞存渶澶ц鍒掗€熷害鍒楄〃, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑(璺濈瑙﹀彂鏃犳晥),鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
     *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t move_circle_eaxis(const std::vector<double> & p1, const std::vector<double> & p2, double v, double a, double rad, int32_t mode, const std::vector<double> & qnear, const std::string& tool, const std::string& wobj, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, bool block, const OP& op = _op, bool def_acc = false);
    /**
     * @brief 鎺у埗鏈烘鑷傛湯绔粠褰撳墠鐘舵€佹寜鐓х洿绾胯矾寰勭Щ鍔ㄥ埌鐩爣鐘舵€?     * @param p 瀵瑰簲鏈鐨勪綅濮? 浣嶇疆鍗曚綅: m, 濮挎€佷互Rx銆丷y銆丷z琛ㄧず, 鍗曚綅: rad
     * @param v 鏈閫熷害, 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鍗曚綅: m/s^2
     * @param q_near 鐩爣鐐归檮杩戜綅缃搴旂殑鍏宠妭瑙掑害, 鐢ㄤ簬纭畾閫嗚繍鍔ㄥ閫夎В, 涓虹┖鍒楄〃鏃朵娇鐢ㄥ綋鍓嶄綅缃?     * @param tool   璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖瀛楃涓叉椂榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ュ叿
     * @param wobj   璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖瀛楃涓叉椂榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ヤ欢鍧愭爣绯?     * @param scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉?     * @param epose 鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮), 璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param eaxis_v 澶栭儴杞存渶澶ц鍒掗€熷害, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block  鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥? 鍙己鐪? 榛樿涓洪潪闃诲
     * @param kp 姣斾緥鍙傛暟, 榛樿鍊?00, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param kd 寰垎鍙傛暟, 榛樿鍊?5, 鍙己鐪? 寤鸿浣跨敤榛樿鍙傛暟
     * @param smooth_vel 閫熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[1-10]锛屽綋蹇€熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂锛屾帹鑽愪娇鐢ㄨ緝澶у弬鏁板凡淇濊瘉閫熷害鐨勫钩婊戝害锛屽惁鍒欏彲鏍规嵁瀹為檯闇€瑕侀檷浣庡弬鏁版彁楂樼簿搴?     * @param smooth_acc 鍔犻€熷害骞虫粦鍙傛暟, 榛樿鍊?0, 鍙己鐪? 鑼冨洿[0-1]锛屽綋蹇€熻繛缁彂閫佸瘑闆嗙鏁ｇ偣浣嶄笖鏃犳硶淇濊瘉鐐逛綅闂撮殧鍧囧寑鎬ф椂锛屾帹鑽愪娇鐢ㄨ緝澶у弬鏁颁互淇濊瘉鍔犻€熷害鐨勫钩婊戝害锛屽惁鍒欏彲鏍规嵁瀹為檯闇€瑕侀檷浣庡弬鏁版彁楂樿窡韪簿搴?     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
     *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t servol_eaxis(const std::vector<double> & pose_list, double v, double a, const std::vector<double> & q_near, const std::string& tool, const std::string& wobj,
                         const std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v,
                         bool block = false, double kp = 200, const double kd = 25, double smooth_vel = 10, double smooth_acc = 10);
    /**
     * @brief 鍒ゆ柇鏈哄櫒浜烘槸鍚﹁兘杩愬姩鍒伴槦鍒楅噷鐨勭洰鏍囦綅濮?     * @param base 鍩哄潗鏍囧湪涓栫晫鍧愭爣绯讳腑鐨勪綅缃?     * @param tool 宸ュ叿鍧愭爣绯诲湪娉曞叞鍧愭爣绯讳腑鐨勬弿杩?     * @param wobj 宸ヤ欢鍧愭爣绯诲湪涓栫晫鍧愭爣绯讳腑鐨勪綅缃?     * @param ref_pos 鏈哄櫒浜哄叧鑺傚弬鑰冭搴?     * @param check_points 闇€瑕佺‘璁ゅ彲杈炬€ф鏌ョ殑鐐逛綅鍒楄〃
     * @return 鍙揪鎬ф鏌ョ殑缁撴灉
     */
    ReachabilityParams reach_check( const std::vector<double> &base, const std::vector<double> &tool, const std::vector<double> &wobj, const std::vector<double> &ref_pos, const std::vector<std::vector<double> > &check_points);
    /**
     * @brief 鎺у埗澶栭儴杞村拰鏈哄櫒浜烘墽琛岀偣鍔?     * @param name 鐩爣澶栭儴杞寸殑杞村簭鍙?     * @param direction 杩愬姩鏂瑰悜, -1:璐熸柟鍚? 1:姝ｆ柟鍚?     * @param vel 閫熷害鐧惧垎姣?     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t move_jog_eaxis(const std::string& name, int32_t direction, double vel, bool block);
    /**
     * @brief 鑾峰彇澶栭儴杞寸殑褰撳墠淇℃伅
     * @param info 褰撳墠浣嶇疆, 鐘舵€? 閫熷害, 鍔犻€熷害
     */
    void get_eaxis_info(std::vector<EAxisInfo> & info);
    /**
     * @brief 鍚姩澶栭儴杞存柟妗?     * @param scheme_name 澶栭儴杞存柟妗堝悕绉?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t enable_eaxis_scheme(const std::string& scheme_name);
    /**
     * @brief 缁撴潫澶栭儴杞存柟妗?     * @param scheme_name 澶栭儴杞存柟妗堝悕绉?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t disable_eaxis_scheme(const std::string& scheme_name);
    /**
     * @brief 璁剧疆鐗靛紩鏃剁殑鍙傛暟
     * @param space        鐗靛紩绫诲瀷, 0: 鍏宠妭绌洪棿, 1: 绗涘崱灏旂┖闂?     * @param joint_scale  鍏宠妭鏌旈『搴? 鍏冪礌鏁伴噺蹇呴』涓烘満鍣ㄤ汉鍏宠妭鏁伴噺
     * @param cart_scale   绗涘崱灏旀煍椤哄害, 鍏冪礌鏁伴噺蹇呴』涓?涓?     * @param coord_type   绗涘崱灏旂ず鏁欏弬鑰冨潗鏍囩郴绫诲瀷, 0: 涓栫晫, 1: 鍩哄骇, 2: 宸ュ叿, 3: 宸ヤ欢
     * @param direction    鐗靛紩鏂瑰悜婵€娲? true: 婵€娲? false: 涓嶆縺娲?     * @param global_scale 鍏ㄥ眬鐗靛紩鏌旈『搴?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_hand_teach_parameter(const int32_t space, const std::vector<int32_t> joint_scale, const std::vector<int32_t> cart_scale, const int32_t coord_type, const std::vector<bool> & direction, const int32_t global_scale);
    /**
     * @brief 绀烘暀鍣ㄦ寜閿殑jog绫诲瀷
     * @param type 1:鍏宠妭, 2:绗涘崱灏?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_pendant_type(const int32_t type);
    /**
     * @brief 璁剧疆铻嶅悎棰勮鍙栭厤缃?     * @param per 鐧惧垎姣?%)
     * @param num 棰勮鍙栬繍鍔ㄨ剼鏈暟閲?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_blend_ahead(const int32_t per, int num = 1);
    /**
     * @brief 寮€鍚疄鏃舵帶鍒舵ā寮?     * @param mode  瀹炴椂鎺у埗妯″紡, 0锛氬叧鑺備綅缃? 1锛氬叧鑺傞€熷害, 2锛氬叧鑺傚姏鐭? 3锛氱┖闂翠綅缃? 4锛氱┖闂撮€熷害
     * @param filter_bandwidth 瀹炴椂鎺у埗鎸囦护婊ゆ尝鍣ㄥ甫瀹? 鍗曚綅Hz, 榛樿100Hz
     * @param com_lost_time 瀹炴椂鎺у埗閫氳鏁版嵁涓㈠け鐩戞帶淇濇姢鏃堕棿, 鍗曚綅s, 榛樿0.02s
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t start_realtime_mode(int32_t mode, double filter_bandwidth, double com_lost_time);
    /**
     * @brief 缁撴潫瀹炴椂鎺у埗妯″紡
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t end_realtime_mode();
    /**
     * @brief 瀹炴椂鏁版嵁鍏ラ槦
     * @param realtime_data 瀹炴椂鏁版嵁
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t realtime_data_enqueue(const std::vector<RealTimeData> &realtime_data, bool block);
    /**
     * @brief 娓呯┖瀹炴椂鏁版嵁闃熷垪
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t clear_realtime_data_queue();
    /**
     * @brief 鑾峰彇褰撳墠瀹炴椂闃熷垪姹犳暟鎹殑鏁伴噺
     * @return 褰撳墠瀹炴椂闃熷垪姹犳暟鎹殑鏁伴噺
     */
    int32_t get_realtime_data_queue_size();
    /**
     * @brief 鏍锋潯杩愬姩鍑芥暟, 鎺у埗鏈哄櫒浜烘寜鐓х┖闂存牱鏉¤繘琛岃繍鍔? 鍦ㄨ繍鍔ㄨ繃绋嬩腑瑙﹀彂瀵瑰簲鐐逛綅鐨凮P鎿嶄綔
     * @param pose_list 鍦ㄨ缃伐浠跺潗鏍囩郴涓嬬殑鏈浣嶅Э鍜孫P鍒楄〃, 鏈€澶氫笉瓒呰繃50涓偣
     * @param v 鏈閫熷害, 鑼冨洿[0.00001, 5], 鍗曚綅: m/s
     * @param a 鏈鍔犻€熷害, 鑼冨洿[0.00001, 鈭?, 鍗曚綅: m/s^2
     * @param tool  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О, 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏?     * @param wobj  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param block 鏄惁闃诲, 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op 鍙己鐪佸弬鏁?     * @param r  铻嶅悎鍗婂緞, 鍗曚綅: m, 榛樿鍊间负 0, 琛ㄧず鏃犺瀺鍚? 褰撴暟鍊煎ぇ浜?鏃惰〃绀轰笌涓嬩竴鏉¤繍鍔ㄨ瀺鍚?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?
     *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t spline_op(const std::vector<PointOP> & pose_list, double v, double a, const std::string& tool, const std::string& wobj, bool block, const OP &op = _op, double r = 0, bool def_acc = false);
    /**
     * @brief 灏嗕竴缁刾oints鐐逛綅鍜岃鐐逛綅涓嬬殑OP淇℃伅杈撳叆鍒版満鍣ㄤ汉鎺у埗鍣ㄤ腑鐨勮建杩规睜, 鍦ㄨ繍鍔ㄨ繃绋嬩腑瑙﹀彂瀵瑰簲鐐逛綅鐨凮P鎿嶄綔
     * @param track 鐐逛綅淇℃伅鍜岃鐐逛綅涓嬬殑OP鍒楄〃.
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t trackEnqueueOp(const std::vector<PointOP> & track, bool block);
    /**
     * @brief 鎵嬭嚜鍔ㄦā寮忓垏鎹?     * @param mode 0:鎵嬪姩妯″紡, 1:鑷姩妯″紡.
     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬?    */
    int32_t switch_mode(const int32_t mode);
    /**
     * @brief 鑾峰彇澶栨帴缂栫爜鍣ㄧ殑CNT鍊?     * @return 澶栨帴缂栫爜鍣ㄧ殑CNT鍊?     */
    int64_t read_encoder_count();
    /**
     * @brief 褰撳墠鏈哄櫒浜哄瀷鍙峰師濮婦H鍙傛暟
     * @param dh 鍘熷DH鍙傛暟, 鍙傛暟椤哄簭a, alpha, d, theta, 鍗曚綅m/rad
     */
    void get_origin_DH(std::vector<std::vector<double> > & dh);
    /**
     * @brief 褰撳墠鏈哄櫒浜哄瀷鍙锋爣瀹氳ˉ鍋垮悗DH鍙傛暟
     * @param calib_dh 琛ュ伩鍚嶥H鍙傛暟, 鍙傛暟椤哄簭a, alpha, d, theta, 鍗曚綅m/rad
     */
    void get_calib_DH(std::vector<std::vector<double> > & calib_dh);
    /**
     * @brief 鑾峰彇鏈哄櫒浜虹郴鍒楀彿, 鍨嬪彿, ext, SN
     * @param type 鏈哄櫒浜虹郴鍒楀彿, 鍨嬪彿, ext, SN
     */
    void get_robot_type(std::vector<std::string> & type);
    /**
     * @brief 鑾峰彇鍏宠妭澶栧姏鐭?     * @param torque 鍏宠妭澶栧姏鐭?     */
    void get_ext_torque(std::vector<double> & torque);
    /**
     * @brief 淇敼SJxx-xx-x.json鏂囦欢鐨凢ric鍊煎拰闆朵綅
     * @param params Fric鍊煎拰闆朵綅
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_dynamic_calibration_params(const std::vector<std::vector<double> > & params);
    /**
     * @brief 鑾峰彇SJxx-xx-x.json鏂囦欢鐨凢ric鍊煎拰闆朵綅
     * @param params Fric鍊煎拰闆朵綅
     * @return
     */
    void get_dynamic_calibration_params(std::vector<std::vector<double> > & params);
    /**
     * @brief 鍚屾鏈哄櫒浜哄弬鏁板埌鏈
     * @param passwd 瀵嗙爜
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t upload_robot_param_to_toolboard(const std::string& passwd);
    /**
     * @brief 鑾峰彇鏈哄櫒浜鸿酱鍑忛€熷櫒姣旂巼
     * @param rated 杞村噺閫熷櫒姣旂巼
     */
    void get_axis_motor_rated_current(std::vector<double> & rated);
    /**
     * @brief 鑾峰彇鏈哄櫒浜鸿酱鍑忛€熷櫒姣旂巼
     * @param kt 杞村噺閫熷櫒姣旂巼
     */
    void get_axis_motor_kt(std::vector<double> & kt);

    /**
     * @brief 淇敼鏈哄櫒浜篋H鍙傛暟
     * @param params 鏈哄櫒浜篋H鍙傛暟 a alpha d beta
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_kinematic_calibration_params(const std::vector<std::vector<double> > & params);
    /**
     * @brief 鑾峰彇鏈哄櫒浜洪浂浣嶄俊鎭?     * @param bias
     */
    void get_pos_bias(std::vector<double> & bias);
    /**
     * @brief 鑾峰彇鏈哄櫒浜簆ose_list绫诲瀷鍏ㄥ眬鍙橀噺鐨勫€?     * @param value pose_list绫诲瀷鍏ㄥ眬鍙橀噺鐨勫€?     * @param name 鍏ㄥ眬鍙橀噺鐨勫悕绉? 濡傛灉鍙橀噺鍦ㄥ煙閲? 鍚嶇О鏍煎紡涓猴細"鍩熷悕.鍙橀噺鍚?
     */
    void get_system_value_lists(std::vector<std::vector<double> > & value, const std::string& name);
    /**
     * @brief 璁剧疆杩愬姩瀛︽爣瀹氳瘑鍒爜
     * @param passwd 瀵嗙爜
     * @param version 鐗堟湰鍙?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_kinematic_calibration_info(const std::string& passwd, const std::string& version);
    /**
     * @brief 璁剧疆鍔ㄥ姏瀛︽爣瀹氳瘑鍒爜
     * @param passwd 瀵嗙爜
     * @param version 鐗堟湰鍙?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_dynamic_calibration_info(const std::string& passwd, const std::string& version);
    /**
     * @brief 璁剧疆闇囧姩鏍囧畾璇嗗埆鐮?     * @param passwd  瀵嗙爜
     * @param version 鐗堟湰鍙?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_vibration_calibration_info(const std::string& passwd, const std::string& version);
    /**
     * @brief 涓褰撳墠姝ｅ湪鎵ц鐨勮繍鍔ㄤ换鍔? 濡傛灉杩樻彁鍓嶉璇诲彇浜嗕笅涓€鏉℃垨澶氭潯杩愬姩鎸囦护杩涜铻嶅悎, 姝ゆ椂棰勮鍙栫殑鎸囦护鍚屾牱浼氳涓
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t abort(const bool block);
    /**
     * @brief 鑾峰彇闇囧姩鍙傛暟
     * @param params
     */
    void get_vibration_calibration_params(std::vector<std::vector<double> > & params);
    /**
     * @brief 淇濆瓨杩愬姩瀛﹀弬鏁板埌鏂囦欢
     * @param passwd 瀵嗙爜
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t save_kinematic_calibration_params(const std::string& passwd);
    /**
     * @brief 淇濆瓨鍔ㄥ姏瀛﹀弬鏁板埌鏂囦欢
     * @param passwd 瀵嗙爜
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t save_dynamic_calibration_params(const std::string& passwd);
    /**
     * @brief save_stiffness_calibration_params
     * @param passwd
     * @return
     */
    int32_t save_stiffness_calibration_params(const std::string& passwd);
    /**
     * @brief get_stiffness_calibration_params
     * @param _return
     */
    void get_stiffness_calibration_params(std::vector<std::vector<double> > & _return);
    /**
     * @brief set_stiffness_calibration_params
     * @param params
     * @return
     */
    int32_t set_stiffness_calibration_params(const std::vector<std::vector<double> > & params);
    /**
     * @brief 鑾峰彇鏈烘鑷傚悇鍏宠妭榛樿閫熷害鍔犻€熷害
     * @param _return 鍏宠妭榛樿閫熷害鍔犻€熷害鍒楄〃, 鍗曚綅: rad/s, rad/s^2
     */
    void get_joint_motion_params(std::vector<std::vector<double> > & _return);
    /**
     * @brief 娓呯┖鎶ラ敊淇℃伅骞跺叧闂脊绐?     */
    void clear_error_message();
    /**
     * @brief 璁＄畻鐩爣杩愬姩绫诲瀷浠庢寚瀹氫綅缃互鏌愪竴鍑犱綍璺緞杩愬姩鍒扮洰鏍囦綅缃湪鎸囧畾鏈€澶ч€熷害/鏈€澶у姞閫熷害绾︽潫涓嬫墍闇€瑕佺殑鏃堕棿
     * @param param 鍙傝€僒rajTimeParams
     * @return  灏忎簬0: 鍙傛暟涓嶅尮閰? 绛変簬0: 鐐逛綅寮傚父, 澶т簬0: 鐢ㄦ椂
     */
    int64_t cal_traj_time(const TrajTimeParams& param);
    /**
     * @brief 鑾峰彇涓绘澘纭欢鏃堕挓, 绮剧‘鍒癿s
     * @return 涓绘澘纭欢鏃堕挓, 鍗曚綅: ms
     */
    int64_t get_hardware_clock();
    /**
     * @brief 鑾峰彇宸ュ叿鍧愭爣绯诲€?     * @param tool 宸ュ叿鍧愭爣绯诲€?闀垮害:10)
     * @param name 涓虹┖: 杩斿洖褰撳墠鍧愭爣绯荤殑鍊? 涓嶄负绌? 杩斿洖鎸囧畾宸ュ叿鍧愭爣绯荤殑鍊?     */
    void get_tool_data(std::vector<double> & tool, const std::string& name);
    /**
     * @brief 鑾峰彇褰撳墠璁剧疆宸ュ叿鐨勮礋杞借川閲忓強璐ㄥ績浣嶇疆
     * @param _return 璐ㄩ噺鍗曚綅: kg,璐ㄥ績浣嶇疆鍗曚綅: m,[mass,x_cog,y_cog,z_cog]
     * @param name 涓虹┖: 杩斿洖褰撳墠鐨勫€? 涓嶄负绌? 杩斿洖鎸囧畾鐨勫€?     */
    void get_tool_load(std::vector<double> & load, const std::string& name);
    /**
     * @brief 鑾峰彇褰撳墠璁剧疆鐨勫伐浠跺潗鏍囩郴鐨勫€?     * @param wobj [x, y, z, rx, ry, rz]宸ヤ欢鍧愭爣绯荤浉瀵逛簬鍩哄潗鏍囩郴鐨勪綅绉? 鍗曚綅: m, rad
     * @param name 涓虹┖: 杩斿洖褰撳墠鐨勫€? 涓嶄负绌? 杩斿洖鎸囧畾鐨勫€?     */
    void get_wobj(std::vector<double> & wobj, const std::string& name);
    /**
     * @brief 鑾峰彇鏈哄櫒浜哄畨瑁呬綅濮?     * @param base 瀹夎浣嶅Э
     */
    void get_base(std::vector<double> & base);
    /**
     * @brief 鑾峰彇Home浣嶇疆
     * @param pose Home浣嶇疆鍏宠妭瑙?     */
    void get_home_pose(std::vector<double> & pose);
    /**
     * @brief 璁剧疆宸ュ叿鏈鐩稿浜庢硶鍏伴潰鍧愭爣绯荤殑鍋忕Щ鍙婅川閲忋€佽川蹇? 璁剧疆鎴愬姛鍚? 鍚庣画杩愬姩鍑芥暟涓殑TCP璁剧疆涓鸿TCP鎴栬€呬负绌烘椂,浣跨敤璇CP鍙傛暟,姝ゅ嚱鏁颁細灏嗗伐绋嬫枃浠朵腑鐨勫€煎悓姝ヤ慨鏀?     * @param name 宸ュ叿鍧愭爣绯荤殑鍚嶇О
     * @param tool 宸ュ叿TCP鍋忕Щ閲?{x_off, y_off,z_off,rx,ry,rz}, 鍗曚綅(m, rad)
     * @param payload 鏈宸ュ叿璐ㄩ噺, 璐ㄥ績, {mass,x_cog,y_cog,z_cog}, 鐩稿浜庢硶鍏板潗鏍囩郴, 鍗曚綅(kg, m)
     * @param inertia_tensor 鏈宸ュ叿鎯噺鐭╅樀鍙傛暟, 鍙傛暟1-6鍒嗗埆瀵瑰簲鐭╅樀xx銆亁y銆亁z銆亂y銆亂z銆亃z鍏冪礌, 鍗曚綅kg*m^2
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_tool_data_workcell(const std::string& name, const std::vector<double> & tool, const std::vector<double> & payload, const std::vector<double> & inertia_tensor) ;
    /**
     * @brief 鏍规嵁鍚嶇О淇敼瑕侀厤缃殑宸ヤ欢鍧愭爣绯? 姝ゅ嚱鏁颁細灏嗗伐绋嬫枃浠朵腑鐨勫€煎悓姝ヤ慨鏀?     * @param name 宸ヤ欢鍧愭爣绯荤殑鍚嶇О
     * @param wobj {x, y, z, rx, ry, rz},鍗曚綅(m, rad)
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_wobj_workcell(const std::string& name, const std::vector<double> & wobj);
    /**
     * @brief 鎺у埗鍗曚釜鎴栧涓閮ㄨ酱鍜屾満鍣ㄤ汉鑱斿姩锛屼笖鏈哄櫒浜哄仛鍘熷湴鎽嗚繍鍔?     * @param tool 宸ュ叿鍧愭爣绯诲悕绉? 涓虹┖瀛楃涓查粯璁や负褰撳墠浣跨敤鐨勫潗鏍囩郴
     * @param wobj 璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param axis 澶嶅悎杩愬姩鍙傝€冭酱鍚? 0涓哄弬鑰冨钩闈㈣酱鍚?, 1涓哄弬鑰冨钩闈㈣酱鍚?. 渚嬪XOY 0浠ｈ〃X杞?1浠ｈ〃Y杞?     * @param time  寤惰繜鏃堕棿鍙傛暟 鍗曚綅ms 褰撲笖浠呭綋eaxis_scheme_name涓虹┖鏃剁敓鏁?     * @param scheme_name 澶栭儴杞存柟妗堝悕绉板垪琛?     * @param epose   鐩爣澶栭儴杞存柟妗堟墍瀵瑰簲鑷敱搴︿綅缃?涓夌淮)鍒楄〃,
     *                璁板綍浣嶇疆鑷敱搴﹀強鍗曚綅鏍规嵁澶栭儴杞存柟妗堟墍璁剧疆鑷敱搴﹀強澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad, m
     * @param eaxis_v 澶栭儴杞存渶澶ц鍒掗€熷害鍒楄〃, 鏍规嵁瀵瑰簲澶栭儴杞存柟妗堢被鍨嬫敼鍙? 鍗曚綅: rad/s, m/s
     * @param block   鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @param op      璇﹁涓婃柟Op鐗规畩绫诲瀷璇存槑(璺濈瑙﹀彂鏃犳晥),鍙己鐪佸弬鏁?     * @param def_acc 鏄惁浣跨敤绯荤粺榛樿鍔犻€熷害, false琛ㄧず浣跨敤鑷畾涔夌殑鍔犻€熷害鍊? true琛ㄧず浣跨敤绯荤粺鑷姩瑙勫垝鐨勫姞閫熷害鍊? 鍙己鐪? 榛樿涓篺alse
     * @return 褰撻厤缃负闃诲鎵ц, 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬? 鑻ユ棤铻嶅悎涓篎inished, 鑻ユ湁铻嶅悎涓篒nterrupt.
     *         褰撻厤缃负闈為樆濉炴墽琛? 杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄殑id, 鐢ㄦ埛鍙互璋冪敤get_noneblock_taskstate(id)鍑芥暟鏌ヨ褰撳墠浠诲姟鐨勬墽琛岀姸鎬?     */
    int32_t move_fixed(const std::string& tool, const std::string& wobj, const int32_t axis, const int32_t time, std::vector<std::string> & scheme_name, const std::vector<std::vector<double> > & epose, const std::vector<double> & eaxis_v, const bool block, const OP& op = _op, const bool def_acc = false);
    /**
     * @brief 灏嗕竴缁刾oints鐐逛綅鍙婂搴旈€熷害(m/s)銆佽瀺鍚堟椂闂?ms)銆佸仠鐣欐椂闂?ms)鍜岃鐐逛綅涓嬬殑OP淇℃伅杈撳叆鍒版満鍣ㄤ汉鎺у埗鍣ㄤ腑鐨勮建杩规睜
     * @param track 鐐逛綅淇℃伅鍜岃鐐逛綅涓嬬殑OP鍒楄〃.
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t track_enqueue_op_vel(const std::vector<PointOP> & track, const bool block);
    /**
     * @brief 鎵ц鏃? 鏈哄櫒浜虹殑宸ュ叿鏈tool灏嗛『搴忓埌杈捐建杩规睜涓殑鐐逛綅鍊肩洿鍒拌建杩规睜涓棤鏂扮殑鐐逛綅.
     *        鎵ц杩囩▼涓? 宸ュ叿鏈tool灏嗕互speed涓巃cc鍦ㄥ伐浠跺潗鏍囩郴wobj涓嬭鍒掕繍鍔?
     *        娉?濡傛灉宸茬粡寮€濮嬫墽琛屽仠姝㈣鍒? 灏嗕笉鍐嶉噸鏂拌幏鍙栬建杩规睜涓殑鏁版嵁, 鐩村埌瀹屾垚鍋滄.
                  鍋滄鍚庡鏋滆建杩规睜涓湁鏂扮殑鐐逛綅, 灏嗛噸鏂版墽琛岃窡闅?涓轰繚璇佽繍鍔ㄨ繛缁€? 寤鸿鑷冲皯淇濊瘉杞ㄨ抗姹犱腑鏈?0涓暟鎹?     * @param acc   鏈€澶ф湯绔姞閫熷害, 鍗曚綅: m/s^2
     * @param tool  璁剧疆浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖瀛楃涓叉椂榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ヤ欢鍧愭爣绯?     * @param wobj  璁剧疆浣跨敤鐨勫伐鍏风殑鍚嶇О,涓虹┖瀛楃涓叉椂榛樿涓哄綋鍓嶄娇鐢ㄧ殑宸ュ叿
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 闃诲鎵ц浠ｈ〃浠诲姟缁撴潫鏃剁姸鎬? 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t track_cart_vel_motion(const double acc, const std::string& tool, const std::string& wobj, const bool block);
    /**
     * @brief 鎸夌収杈撳叆鐨勫亸绉婚噺鍜屽拰鍋忕Щ鏂瑰悜 璁＄畻鍑哄亸绉诲悗鐨勮矾寰勭偣搴忓垪
     * @param path_type 璺緞绫诲瀷, 0:鐩寸嚎, 1:鍦嗗姬 2:鐩寸嚎銆佺洿绾? 3:鐩寸嚎銆佸渾寮? 4:鐩寸嚎銆佸渾寮с€佺洿绾? 5:鍦嗗姬銆佺洿绾裤€佸渾寮? 6:鍙傝€冭緭鍏ヨ矾寰勭被鍨嬮槦鍒?path_type)
     * @param path_point 杞ㄨ抗璺偣搴忓垪
     * @param tool 浣跨敤鐨勫伐鍏峰潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐鍏峰潗鏍囩郴
     * @param wobj 浣跨敤鐨勫伐浠跺潗鏍囩郴鐨勫悕绉? 涓虹┖鏃堕粯璁や负褰撳墠浣跨敤鐨勫伐浠跺潗鏍囩郴
     * @param path_offset 璺緞鍦ㄨ矾寰勫潗鏍囩郴璧风偣澶勭殑鍋忕Щ, 涓や釜鍏冪礌
     * @param path_retract 璺緞鍦ㄨ矾寰勫潗鏍囩郴缁堢偣澶勭殑缂╄繘, 涓や釜鍏冪礌
     * @param tool_rotation 宸ュ叿鑷韩鍙傝€僼ool鐨勬棆杞噺, 涓や釜鍏冪礌
     * @param path_rotation 宸ュ叿鍙傝€冭矾寰勫潗鏍囩郴璧风偣澶勮矾寰勫垏绾挎柟鍚戠殑鏃嬭浆閲?     * @param weld_rotation 鐩稿浜庣剨閬撳潗鏍囩郴鐨凴Y銆丷Z, 鍙己鐪? 涓や釜鍏冪礌
     * @param tool_z_offset 宸ュ叿z鍋忕Щ閲? 鍙己鐪?     * @param path_type     璺緞绫诲瀷搴忓垪, 鍙己鐪?     * @param plane_normals 娉曞悜閲? 鍙己鐪? 涓変釜鍏冪礌
     * @param average_height 鏍规嵁娉曞悜閲忛珮搴﹀钩鍧? 鍙己鐪?     * @return 鍋忕Щ鍚庣殑璺緞鐐瑰簭鍒?     */
    PathOffsetResult path_offset_cal(const int32_t path_type, const std::vector<std::vector<double> > & path_point, const std::string& tool,
                                     const std::string& wobj, const std::vector<double> & path_offset, const std::vector<double> & path_retract,
                                     const std::vector<double> & tool_rotation, const double path_rotation, const std::vector<double> & weld_rotation = std::vector<double>(),
                                     const int32_t tool_z_offset = 0, const std::vector<int32_t> & path_type_list = std::vector<int32_t>(), const std::vector<double> & plane_normals = std::vector<double>(), bool average_height = false);
    /**
     * @brief 璁剧疆鏈烘鑷傜殑瀹夎鏂瑰紡
     * @param installation 瀹夎鏂瑰紡銆?涓や釜鍏冪礌{ry, rz},ry:鏈哄櫒浜虹粫鍩哄骇鍊炬枩寮у害, rz:鏈哄櫒浜虹粫鍩哄骇鏃嬭浆寮у害
     * @return  杩斿洖鍊间唬琛ㄥ綋鍓嶄换鍔＄粨鏉熸椂鐨勭姸鎬?     */
    int32_t set_installation(const std::vector<double> & installation);
    /**
     * @brief 鑾峰彇鏈烘鑷傜殑瀹夎鏂瑰紡
     * @return  褰撳墠瀹夎鏂瑰紡銆?涓や釜鍏冪礌{ry, rz},ry:鏈哄櫒浜虹粫鍩哄骇鍊炬枩寮у害, rz:鏈哄櫒浜虹粫鍩哄骇鏃嬭浆寮у害
     */
    std::vector<double> get_installation();
    /**
     * @brief 寮€鍚縺鍏夎窡韪姛鑳?     * @return 闈為樆濉炴墽琛屼唬琛ㄤ换鍔＄殑ID
     */
    int32_t enable_laser_track();
    /**
     * @brief 璁剧疆婵€鍏夎窡韪姛鑳界浉鍏冲弬鏁?     * @param plane 琛ュ伩閲忓湪宸ュ叿鍧愭爣绯讳腑鎵€鍦ㄥ钩闈? 0: X-Y骞抽潰, 1: X-Z骞抽潰, 2: Y-Z骞抽潰
     * @param freq  鏁版嵁鏇存柊鍙傝€冮鐜?     * @param lead_len  鑾峰彇鐨勫亸宸噺鍦ㄤ富璺緞涓婄殑鎻愬墠璺濈, 鍗曚綅m, (鏆傛椂涓嶉渶瑕?
     * @param active    琛ュ伩閲忔柟鍚戝紑鍏? 鍙傝€冨搴旇ˉ鍋垮钩闈? 鍙橀噺椤哄簭涓篨-Y-Z涓袱涓钩闈㈡墍鍦ㄦ柟鍚戦『搴? 0: 鍏抽棴, 1: 鎵撳紑
     * @param kp        琛ュ伩鏂瑰悜涓婄殑鎺у埗kp绯绘暟
     * @param kd        琛ュ伩鏂瑰悜涓婄殑鎺у埗kd绯绘暟
     * @param offset    琛ュ伩鏂瑰悜涓婃渶澶цˉ鍋垮亸绉婚噺, 鍗曚綅m
     * @param offset_vel  琛ュ伩鏂瑰悜涓婃渶澶цˉ鍋块€熷害, 鍗曚綅m/s
     * @param filter_coe  琛ュ伩鏂瑰悜涓婅ˉ鍋块噺婊ゆ尝绯绘暟
     * @param path_length_correction  璺緞闀垮害淇
     * @param track_type  true: 琛ㄧず浣跨敤璁板綍鐨勬暟鎹?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_laser_track_params(int32_t plane, int32_t freq, int32_t lead_len, const std::vector<double> & active,
                                   const std::vector<double> & kp, const std::vector<double> & kd, const std::vector<double> & offset,
                                   const std::vector<double> & offset_vel, const std::vector<double> & filter_coe, bool path_length_correction, bool track_type);
    /**
     * @brief 鍏抽棴婵€鍏夎窡韪姛鑳?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t disable_laser_track();
    /**
     * @brief 娓呯┖璁板綍鐨勫亸绉绘暟鎹?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t reset_laser_track();
    /**
     * @brief 娣诲姞鍩轰簬涓栫晫鍧愭爣绯诲亸绉荤殑鐐逛綅
     * @param pos 鐐逛綅
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t write_laser_search_pos(const std::vector<double> & pos);
    /**
     * @brief 鐢靛姬璺熻釜绯荤粺鍙傛暟璁剧疆
     * @param coeff_K           寰幆闃熷垪绯绘暟  鍗曚綅:娆? K鈮? 鏁版嵁閲囬泦闀垮害绯绘暟,K涓憜鍔ㄥ懆鏈熷唴涓嶈繘琛岃窡韪?     * @param lag_time          婊炲悗鏃堕棿  鍗曚綅:ms, t鈮?, 鐢垫祦鍙嶉鏁版嵁婊炲悗鏃堕棿锛岀剨鏈轰笉鍚岋紝婊炲悗鏃堕棿涓嶅悓
     * @param start_time        寤惰繜璺熻釜鏃堕棿  鍗曚綅:ms, t鈮?, 閬垮厤璧峰姬寮€濮嬮樁娈电數娴佷笉绋筹紝褰卞搷璺熻釜鏁堟灉
     * @param sensi_coeff       鏁忔劅绯绘暟, 涓€琛屼袱鍒? 10鈮鈮?.1, 璋冭妭鐩稿簲鐨勭籂鍋忚兘鍔涚殑鍙傛暟锛岃寖鍥?0.1-10 涔嬮棿銆傛帹鑽愭晱鎰熺郴鏁拌缃?0.3-1.0
     * @param diff_constant     鐢垫祦宸父閲?x>0, 鐢ㄤ簬璺熻釜绠楁硶鐨勫父鏁帮紝鐒婁笣鐩村緞 1.2mm 鏃朵负12
     * @param diff_value        鐢垫祦宸瀹氬€?鍗曚綅:A i鈮?, 鐢ㄤ簬鐢垫祦宸湪璁惧畾鍊艰寖鍥村唴涓嶈繘琛岀籂鍋?     * @param track_type        false:鐢垫祦璺熻釜, true:鐢靛帇璺熻釜
     * @param cal_lag_time      鍚敤璁＄畻婊炲悗鏃堕棿
     * @param arc_direction     鍦嗗姬鐒婃帴鏂瑰悜,false:鐒婃帴鍜屽渾骞抽潰鍨傜洿,true:鐒婃帴鍜屽渾骞抽潰骞宠
     * @param ref_cycle_times   鍩哄噯鍛ㄦ湡 6鈮鈮? 榛樿鍊间负1
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_arc_system_params(double coeff_K, int32_t lag_time, int32_t start_time, const std::vector<double> & sensi_coeff,
                                  double diff_constant, double diff_value, bool voltage_track, bool cal_lag_time,
                                  bool arc_direction, int32_t ref_cycle_times);
    /**
     * @brief 鐢靛姬璺熻釜鍙傛暟璁剧疆
     * @param freq      鏁版嵁鏇存柊鍙傝€冮鐜?     * @param active    琛ュ伩閲忔柟鍚戝紑鍏? 涓€琛屼袱鍒? 鍙傝€冨搴旇ˉ鍋垮钩闈? 鍙橀噺椤哄簭涓篨-Y-Z涓袱涓钩闈㈡墍鍦ㄦ柟鍚戦『搴?     * @param kp        琛ュ伩鏂瑰悜涓婄殑鎺у埗kp绯绘暟, 涓€琛屼袱鍒?     * @param kd        琛ュ伩鏂瑰悜涓婄殑鎺у埗kd绯绘暟, 涓€琛屼袱鍒?     * @param max_displacement      琛ュ伩鏂瑰悜涓婃渶澶цˉ鍋垮亸绉婚噺, 涓€琛屼袱鍒? 鍗曚綅m
     * @param max_displacement_vel  琛ュ伩鏂瑰悜涓婃渶澶цˉ鍋块€熷害, 涓€琛屼袱鍒? 鍗曚綅m/s
     * @param base_current    鍩哄噯鐢垫祦
     * @param track_type      璺熻釜鏂瑰紡, false:鍋忕Щ閲忚窡韪?true:鐢靛姬璺熻釜
     * @param max_displacement_cycle 鍗曞懆鏈熻ˉ鍋挎柟鍚戜笂鏈€澶цˉ鍋垮亸绉婚噺锛屼竴琛屼袱鍒? 鍗曚綅m
     * @param constant_bias    宸﹀彸宸ˉ鍋块噺 (鍔犲湪宸﹀嘲涓?
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_arc_track_params(int32_t freq, const std::vector<bool> & active, const std::vector<double> & kp, const std::vector<double> & kd,
                                 const std::vector<double> & max_displacement, const std::vector<double> & max_displacement_vel, double base_current,
                                 bool track_type, const std::vector<double> & max_displacement_cycle, double constant_bias);
    /**
     * @brief 鍚敤鐢靛姬璺熻釜
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t enable_arc_track(bool block);
    /**
     * @brief 鍏抽棴鐢靛姬璺熻釜
     * @param block 鎸囦护鏄惁闃诲鍨嬫寚浠? 濡傛灉涓篺alse琛ㄧず闈為樆濉炴寚浠? 鎸囦护浼氱珛鍗宠繑鍥?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t disable_arc_track(bool block);
    /**
     * @brief 鑾峰彇婊炲悗鏃堕棿
     * @param _return 婊炲悗鏃堕棿
     */
    std::vector<int32_t> get_arc_track_lag_time();
    /**
     * @brief 閲嶇疆鐢靛姬璺熻釜鐨勬暟鎹?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t reset_arc_track();
    /**
     * @brief 娣诲姞褰撳墠鐢靛姬璺熻釜鐨勬暟鎹?     * @param data 鐢垫祦鎴栫數鍘?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t write_arc_current_data(double current);
    /**
     * @brief 娓呴櫎鐢靛姬璺熻釜鐨勬暟鎹?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t clear_arc_current_data();
    /**
     * @brief 寮€鍚礋杞借鲸璇?     * @return 璐熻浇杈ㄨ瘑缁撴灉, 鍖呭惈璐熻浇鍜岃川蹇? [mass,x_cog,y_cog,z_cog], 鍗曚綅: kg, m
     */
    std::vector<double> start_load_identification();
    /**
     * @brief 鑾峰彇鎸囧畾澶栭儴杞存柟妗堢殑鍩哄潗鏍囩郴
     * @param eaxis_scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @return 鐩爣澶栭儴杞存柟妗堢殑鍩哄潗鏍囩郴
     */
    std::vector<std::vector<double> > get_eaxis_coord(const std::vector<std::string> & eaxis_scheme_name);
    /**
     * @brief 璁剧疆澶栭儴杞存柟妗堢殑鍩哄潗鏍囩郴
     * @param eaxis_scheme_name 鐩爣澶栭儴杞存柟妗堝悕绉板垪琛?     * @param coord_list 鐩爣鍩哄潗鏍囩郴鍒楄〃
     * @return 浠诲姟鎵ц缁撴灉
     */
    int32_t set_eaxis_coord(const std::vector<std::string> & eaxis_scheme_name, const std::vector<std::vector<double> > & coord_list);
    /**
     * @brief 璁剧疆宸ュ叿鏈鐩稿浜庡熀鍧愭爣绯荤殑鍋忕Щ, 璁剧疆鎴愬姛鍚? 鍚庣画杩愬姩鍑芥暟涓殑TCP璁剧疆涓鸿TCP鎴栬€呬负绌烘椂,浣跨敤璇CP鍙傛暟
     * @param name           宸ュ叿鍧愭爣绯荤殑鍚嶅瓧
     * @param tool_offset    宸ュ叿TCP鍋忕Щ閲?[x_off, y_off,z_off,rx,ry,rz], 鍗曚綅: m, rad
     * @param payload        鏈璐熻浇璐ㄩ噺, 璐ㄥ績, [mass,x_cog,y_cog,z_cog], 鍗曚綅: kg, m
     * @param inertia_tensor 鏈宸ュ叿鎯噺鐭╅樀鍙傛暟, 鍙傛暟1-6鍒嗗埆瀵瑰簲鐭╅樀xx銆亁y銆亁z銆亂y銆亂z銆亃z鍏冪礌, 鍗曚綅: kg*m^2
     * @return 杩斿洖褰撳墠浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_remote_tool_data(const std::string& name, const std::vector<double> & tool_offset, const std::vector<double> & payload, const std::vector<double> & inertia_tensor);
    /**
     * @brief 璁剧疆宸ュ叿鏈鐩稿浜庡熀鍧愭爣绯荤殑鍋忕Щ鍙婅川閲忋€佽川蹇? 璁剧疆鎴愬姛鍚? 鍚庣画杩愬姩鍑芥暟涓殑TCP璁剧疆涓鸿TCP鎴栬€呬负绌烘椂,浣跨敤璇CP鍙傛暟,姝ゅ嚱鏁颁細灏嗗伐绋嬫枃浠朵腑鐨勫€煎悓姝ヤ慨鏀?     * @param name           宸ュ叿鍧愭爣绯荤殑鍚嶇О
     * @param tool_offset    宸ュ叿TCP鍋忕Щ閲?{x_off, y_off,z_off,rx,ry,rz}, 鍗曚綅(m, rad)
     * @param payload        鏈宸ュ叿璐ㄩ噺, 璐ㄥ績, {mass,x_cog,y_cog,z_cog}, 鐩稿浜庢硶鍏板潗鏍囩郴, 鍗曚綅(kg, m)
     * @param inertia_tensor 鏈宸ュ叿鎯噺鐭╅樀鍙傛暟, 鍙傛暟1-6鍒嗗埆瀵瑰簲鐭╅樀xx銆亁y銆亁z銆亂y銆亂z銆亃z鍏冪礌, 鍗曚綅kg*m^2
     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t set_remote_tool_data_workcell(const std::string& name, const std::vector<double> & tool_offset, const std::vector<double> & payload, const std::vector<double> & inertia_tensor);
    /**
     * @brief 鍐欏閮ㄤ粠绔欑殑PDO鏁版嵁
     * @param name  鍙橀噺鍚嶇О, "general_process_data.***"
     * @param value 鏈熸湜鍊?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t write_ecslave_pdo(const std::string& name, const int32_t value);
    /**
     * @brief 璇诲閮ㄤ粠绔欑殑PDO鏁版嵁
     * @param name  鍙橀噺鍚嶇О, "general_process_data.***"
     * @param value 瀹為檯鍊?     * @return 浠诲姟缁撴潫鏃剁殑鐘舵€?     */
    int32_t read_ecslave_pdo(const std::string& name, int32_t& value);
    /**
     * @brief add_path_points
     * @param points
     * @return
     */
    int32_t add_path_points(const std::vector<PathPoint>& points);
    /**
     * @brief start_move_by_path
     * @param block
     * @return
     */
    int32_t start_move_by_path();
    /**
     * @brief end_move_by_path
     * @return
     */
    int32_t stop_move_by_path();
    /**
     * @brief clear_path
     * @return
     */
    int32_t clear_path();
    /**
     * @brief get_path_points_size
     * @return
     */
    int32_t get_path_points_size();

private:
    std::shared_ptr<apache::thrift::transport::TSocket> _socket;        // SDK鍐呴儴浣跨敤, 寮€鍙戜汉鍛樻棤闇€鍏冲績
    std::shared_ptr<apache::thrift::transport::TTransport> _transport;  // SDK鍐呴儴浣跨敤, 寮€鍙戜汉鍛樻棤闇€鍏冲績
    std::shared_ptr<apache::thrift::protocol::TProtocol> _protocol;     // SDK鍐呴儴浣跨敤, 寮€鍙戜汉鍛樻棤闇€鍏冲績
    std::shared_ptr<RPCRobotClient> _robot;                             // SDK鍐呴儴浣跨敤, 寮€鍙戜汉鍛樻棤闇€鍏冲績
    std::string _serverIP;                                              // 鏈哄櫒浜篒P
    bool _idle;                                                         // SDK鍐呴儴浣跨敤, 寮€鍙戜汉鍛樻棤闇€鍏冲績

    static struct OP _op;
    static std::vector<PathPoint> _path_points_internal;
    static bool _stop_move_by_path_flag;
};
}
#endif // _DUCOCOBOTRPC

