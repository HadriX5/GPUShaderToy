import os
import sys
import argparse
import subprocess
import json
import shutil
from pathlib import Path
from jinja2 import Template
from PIL import Image

HTML_TEMPLATE = """
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <title>GPUShaderToy Test Report</title>
    <style>
        body { font-family: Arial, sans-serif; }
        .summary { margin-bottom: 2em; }
        .pass { color: green; }
        .fail { color: red; }
        .test-table { border-collapse: collapse; width: 100%; }
        .test-table th, .test-table td { border: 1px solid #ccc; padding: 8px; text-align: center; }
        .mosaic { display: flex; gap: 10px; justify-content: center; }
        .mosaic img { max-width: 200px; max-height: 150px; border: 1px solid #888; }
        .error { color: #b00; font-size: 0.9em; }
    </style>
</head>
<body>
    <h1>GPUShaderToy Test Report</h1>
    <div class="summary">
        <b>Total tests:</b> {{ total }}<br>
        <b>Passed:</b> <span class="pass">{{ passed }}</span><br>
        <b>Failed:</b> <span class="fail">{{ failed }}</span>
    </div>
    <table class="test-table">
        <tr>
            <th>Test</th>
            <th>Status</th>
            <th>Mosaic (Result / Expected / Diff)</th>
            <th>Error Data</th>
        </tr>
        {% for t in tests %}
        <tr>
            <td>{{ t.name }}</td>
            <td class="{{ 'pass' if t.passed else 'fail' }}">{{ 'PASS' if t.passed else 'FAIL' }}</td>
            <td>
                <div class="mosaic">
                    <img src="{{ t.result_img }}" alt="Result">
                    <img src="{{ t.expected_img }}" alt="Expected">
                    <img src="{{ t.diff_img }}" alt="Diff">
                </div>
            </td>
            <td>
                {% if t.error_data %}
                <div class="error">
                    {{ t.error_data|safe }}
                </div>
                {% endif %}
            </td>
        </tr>
        {% endfor %}
    </table>
</body>
</html>
"""

def run_test(bin_path, scene_path, expected_img, out_dir, tolerance=0):
    base = Path(scene_path).stem
    result_img = out_dir / f"{base}_result.png"
    diff_img = out_dir / f"{base}_diff.png"
    json_out = out_dir / f"{base}_result.json"

    cmd = [
        str(bin_path),
        "--scene", str(scene_path),
        "--reference", str(expected_img),
        "--diff-out", str(diff_img),
        "--out", str(result_img),
        "--json-out", str(json_out),
    ]
    if tolerance:
        cmd += ["--tolerance", str(tolerance)]

    proc = subprocess.run(cmd, capture_output=True, text=True)
    passed = proc.returncode == 0
    error_data = ""
    metrics = {}
    if json_out.exists():
        try:
            with open(json_out) as f:
                metrics = json.load(f)
        except Exception as e:
            error_data += f"JSON error: {e}\n"
    else:
        error_data += "No JSON output generated.\n"
    if proc.stderr:
        error_data += proc.stderr

    if result_img.exists() and Path(expected_img).exists():
        try:
            result_size = Image.open(result_img).size
            expected_size = Image.open(expected_img).size
            error_data += f"Result size: {result_size[0]}x{result_size[1]}<br>"
            error_data += f"Reference size: {expected_size[0]}x{expected_size[1]}<br>"
            if result_size != expected_size:
                error_data += "Size mismatch: output and reference must have exactly the same dimensions.<br>"
        except Exception as e:
            error_data += f"Image size check error: {e}<br>"

    if metrics:
        error_data += f"Max abs diff: {metrics.get('maxAbsChannelDiff', '?')}<br>"
        error_data += f"Mean abs diff: {metrics.get('meanAbsChannelDiff', '?')}<br>"
        error_data += f"Different pixels: {metrics.get('differentPixels', '?')}<br>"
    return {
        "name": base,
        "passed": passed,
        "result_img": os.path.relpath(result_img, out_dir),
        "expected_img": os.path.relpath(expected_img, out_dir),
        "diff_img": os.path.relpath(diff_img, out_dir),
        "error_data": error_data.replace('\n', '<br>'),
    }

def copy_image_for_test(src, dst):
    # Keep reference image unchanged for strict comparison.
    shutil.copy2(src, dst)

def main():
    parser = argparse.ArgumentParser(description="Batch test GPUShaderToy scenes and generate HTML report.")
    parser.add_argument('--scenes-folder', required=True)
    parser.add_argument('--expected-folder', required=True)
    parser.add_argument('--bin', required=True)
    parser.add_argument('--out-folder', required=True)
    parser.add_argument('--tolerance', type=int, default=0)
    args = parser.parse_args()

    scenes = sorted(Path(args.scenes_folder).glob('*.json'))
    expected_imgs = {p.stem: p for p in Path(args.expected_folder).glob('*.png')}
    out_dir = Path(args.out_folder)
    out_dir.mkdir(parents=True, exist_ok=True)

    tests = []
    for scene in scenes:
        base = scene.stem
        if base not in expected_imgs:
            print(f"[SKIP] No expected image for {base}")
            continue
        expected_img = expected_imgs[base]

        # Copy expected image to out_dir for HTML and for comparison
        expected_img_out = out_dir / f"{base}_expected.png"
        copy_image_for_test(expected_img, expected_img_out)
        test_result = run_test(
            bin_path=args.bin,
            scene_path=scene,
            expected_img=expected_img_out,
            out_dir=out_dir,
            tolerance=args.tolerance
        )
        tests.append(test_result)
        print(f"[{'PASS' if test_result['passed'] else 'FAIL'}] {base}")

    passed = sum(1 for t in tests if t['passed'])
    failed = len(tests) - passed
    template = Template(HTML_TEMPLATE)
    html = template.render(
        total=len(tests),
        passed=passed,
        failed=failed,
        tests=tests
    )
    report_path = out_dir / "report.html"
    with open(report_path, "w") as f:
        f.write(html)
    print(f"\nHTML report generated: {report_path}")

if __name__ == "__main__":
    main()
