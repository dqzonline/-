import random

def generate_problem():
    op = random.choice(['+', '-'])
    if op == '+':
        # a + b <= 20
        # Ensure a and b are at least 1? Yes.
        # Ensure sum is at least something? 
        a = random.randint(1, 19)
        b = random.randint(1, 20 - a)
        return f"{a} + {b} ="
    else:
        # a - b >= 0
        a = random.randint(1, 20)
        b = random.randint(1, a) # Result can be 0
        return f"{a} - {b} ="

pages = []
for _ in range(20):
    page_problems = [generate_problem() for _ in range(20)]
    pages.append(page_problems)

html_content = """
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <title>1-20加减法练习题</title>
    <style>
        body {
            font-family: "Arial", sans-serif;
            margin: 0;
            padding: 0;
            background-color: #f0f0f0;
        }
        .page {
            background-color: white;
            width: 210mm;
            min-height: 297mm;
            padding: 20mm;
            margin: 10mm auto;
            box-sizing: border-box;
            box-shadow: 0 0 10px rgba(0,0,0,0.1);
            position: relative;
        }
        @media print {
            body {
                background-color: white;
                margin: 0;
            }
            .page {
                margin: 0;
                box-shadow: none;
                page-break-after: always;
                min-height: auto;
                height: 100vh;
            }
        }
        h1 {
            text-align: center;
            font-size: 24px;
            margin-bottom: 40px;
            margin-top: 0;
        }
        .problem-grid {
            display: grid;
            grid-template-columns: repeat(2, 1fr); /* 2 columns */
            column-gap: 40px;
            row-gap: 30px;
            font-size: 22px;
        }
        .problem {
            padding: 5px;
            display: flex;
            justify-content: space-between;
        }
        .footer {
            position: absolute;
            bottom: 10mm;
            left: 0;
            width: 100%;
            text-align: center;
            font-size: 12px;
            color: #888;
        }
    </style>
</head>
<body>
"""

for i, page_problems in enumerate(pages):
    html_content += f'<div class="page">\n'
    html_content += f'    <h1>1-20 加减法练习 (第 {i+1} 套)</h1>\n'
    html_content += f'    <div class="problem-grid">\n'
    for prob in page_problems:
        html_content += f'        <div class="problem"><span>{prob}</span> <span>_____</span></div>\n'
    html_content += f'    </div>\n'
    html_content += f'    <div class="footer">日期: _______________   分数: _______________</div>\n'
    html_content += f'</div>\n'

html_content += """
</body>
</html>
"""

with open("math_problems.html", "w", encoding="utf-8") as f:
    f.write(html_content)

print("Generated math_problems.html")
