from docx import Document
from docx.shared import Pt
from docx.enum.text import WD_ALIGN_PARAGRAPH

# ==========================================
# 1. 官方参数定义 (源自 CST92F30 V1.5 手册)
# ==========================================
DATASHEET_REF = "CST92F30 Datasheet V1.5 (Table 4 & 5)"

# 芯片电气参数
CHIP_SPECS = {
    'v_in': '1.8 ~ 3.6 V',
    'i_sleep': 2.0,       # uA (Table 4)
    'i_tx_0dbm': 8000.0,  # uA (Table 4, 8mA @ 0dBm)
    'i_rx': 8000.0,       # uA (Table 4)
    'tx_time_est': 4.0    # ms (3通道广播估算耗时)
}

# 电池参数 (CR2032 / CR2450 / CR2477)
BATTERIES = [
    {'name': 'CR2032', 'cap': 160},
    {'name': 'CR2450', 'cap': 450},
    {'name': 'CR2477', 'cap': 800},
]

# ==========================================
# 2. 计算逻辑
# ==========================================
def calc_current_and_life(adv_ms, scan_ms, win_ms):
    # 广播平均电流
    i_adv = (CHIP_SPECS['tx_time_est'] / adv_ms) * CHIP_SPECS['i_tx_0dbm']
    
    # 监听平均电流
    i_scan = 0
    duty = 0
    if scan_ms > 0 and win_ms > 0:
        duty = (win_ms / scan_ms)
        i_scan = duty * CHIP_SPECS['i_rx']
    
    i_total = CHIP_SPECS['i_sleep'] + i_adv + i_scan
    
    # 计算所有电池寿命 (天)
    lives = []
    for bat in BATTERIES:
        if i_total > 0:
            life_days = (bat['cap'] * 1000) / i_total / 24
        else:
            life_days = 0
        lives.append(life_days)
    
    return i_total, duty * 100, lives

def fmt_life(days):
    if days < 30: return f"{days:.1f} 天"
    elif days < 365: return f"{days/30:.1f} 月"
    else: return f"{days/365:.1f} 年"

# ==========================================
# 3. 生成 Word 报告
# ==========================================
doc = Document()

# 标题
title = doc.add_heading('CST92F30 蓝牙信标功耗评估报告', 0)
title.alignment = WD_ALIGN_PARAGRAPH.CENTER
doc.add_paragraph(f"数据来源: {DATASHEET_REF}").italic = True

# --- 第一部分: 官方参数核对 ---
doc.add_heading('1. 芯片参数核对 (Table 4)', level=1)
table1 = doc.add_table(rows=1, cols=3)
table1.style = 'Table Grid'
h1 = table1.rows[0].cells
h1[0].text = '参数项'; h1[1].text = '手册典型值'; h1[2].text = '评价'

data1 = [
    ['Sleep电流', '2 uA', '合格'],
    ['RX电流', '8 mA', '偏高 (耗电主要来源)'],
    ['TX电流', '8 mA (@0dBm)', '偏高'],
    ['DCDC要求', '需外接电感 L1', '必须接! 否则功耗可能翻倍']
]
for row in data1:
    r = table1.add_row().cells
    for i in range(3): r[i].text = row[i]

# --- 第二部分: 多场景对比矩阵 ---
doc.add_heading('2. 广播与监听配置对寿命的影响', level=1)
doc.add_paragraph('注：监听间隔(Scan Interval) 对降低功耗有显著作用。')

# 创建表格 (6列：场景, 参数, 电流, CR2032, CR2450, CR2477)
table2 = doc.add_table(rows=1, cols=6)
table2.style = 'Table Grid'
h2 = table2.rows[0].cells
h2[0].text = '场景模式'
h2[1].text = '参数配置 (广播/监听/窗口)'
h2[2].text = '平均电流'
h2[3].text = 'CR2032\n(160mAh)'
h2[4].text = 'CR2450\n(450mAh)'
h2[5].text = 'CR2477\n(800mAh)'

# 定义场景 (名称, 广播间隔, 监听间隔, 监听窗口)
scenarios = [
    ("标准基准", 1000, 1000, 10),     # 1s/1s/10ms
    ("省电模式A", 1000, 2000, 10),    # 1s/2s/10ms (拉长监听间隔)
    ("省电模式B", 2000, 2000, 10),    # 2s/2s/10ms (双倍优化)
    ("高耗能", 1000, 500, 10),        # 0.5s监听 (唤醒频繁)
    ("长窗口", 1000, 1000, 50),       # 50ms窗口 (极耗电)
    ("纯广播", 1000, 0, 0)            # 仅广播
]

for name, adv, scan, win in scenarios:
    curr, duty, lives = calc_current_and_life(adv, scan, win)
    
    # 描述文本
    if scan > 0:
        desc = f"Adv: {adv}ms\nScan Int: {scan}ms\nWin: {win}ms\nDuty: {duty:.2f}%"
    else:
        desc = f"Adv: {adv}ms\n监听关闭"
        
    row = table2.add_row().cells
    row[0].text = name
    row[1].text = desc
    row[2].text = f"{int(curr)} uA"
    
    # 填充电池寿命 (无颜色)
    row[3].text = fmt_life(lives[0]) # CR2032
    row[4].text = fmt_life(lives[1]) # CR2450
    row[5].text = fmt_life(lives[2]) # CR2477

# 保存
filename = 'CST92F30_Final_Clean_Report.docx'
doc.save(filename)
print(f"最终清洁版报告已生成: {filename}")