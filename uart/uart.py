import serial
import time
import matplotlib.pyplot as plt
from reportlab.lib.pagesizes import letter
from reportlab.lib.units import inch
from reportlab.lib.styles import getSampleStyleSheet
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Image


def collect_samples(ser, target_count = 200): 
    x, times, y = [], [], []
    while(len(y) < target_count):
        number = ser.readline().decode('utf-8').strip()
        now = time.perf_counter()
        try:
            number = int(number)
            y.append(number)
            times.append(now)
            x.append(now - times[0])
        except ValueError:
            continue
    return x, y, times 


def plot_counter(x,y, filename = "counter.png" ):
    plt.figure()
    plt.plot(x, y)
    plt.xlabel("Time (seconds)")
    plt.ylabel("Counter value")
    plt.title("Trial firmware Plot")
    plt.grid(True, linestyle="--", alpha = 0.5)
    plt.savefig(filename, dpi=300, bbox_inches='tight')


def plot_differences(x, differences, filename = "difference.png"):
    plt.figure()
    plt.plot(x[1:], differences)
    plt.xlabel("Time (seconds)")
    plt.ylabel("Difference in Counter value")
    plt.title("Difference in Counter Value")
    plt.grid(True, linestyle="--", alpha=0.5)
    plt.savefig(filename, dpi=300, bbox_inches="tight")


def analyze_statistics(x, differences):
    valid_diff = [dif for dif in differences if dif != -100]
    avr_diff = sum(valid_diff) / len(valid_diff) if valid_diff else 0.0
    avg_time_interval = (x[-1] - x[0]) / (len(x) - 1) if len(x) > 1 else 0.0
    unexpected_jumps = [(i, dif) for i, dif in enumerate(differences) if dif not in (1, -100)]

    return unexpected_jumps, avr_diff, avg_time_interval



def make_report(
    pdf_filename,
    counter_img,
    diff_img,
    unexpected_jumps,
    avg_diff_no_rollover,
    avg_time_interval,
):
    doc = SimpleDocTemplate(
        pdf_filename,
        pagesize=letter,
        topMargin=0.5 * inch,
        bottomMargin=0.5 * inch,
    )
    styles = getSampleStyleSheet()
    story = []

    story.append(Paragraph("Firmware Counter Test Report", styles["Title"]))
    story.append(Spacer(1, 0.15 * inch))

    jump_count = len(unexpected_jumps)
    if jump_count == 0:
        status_text = "PASS (0 unexpected jumps)"
    else:
        formatted_jumps = ", ".join(
            f"index {idx}: {val:+d}" for idx, val in unexpected_jumps
        )
        status_text = f"FAIL ({jump_count} unexpected jumps: {formatted_jumps})"

    summary_lines = [
        f"<b>Unexpected Jumps Check:</b> {status_text}",
        f"<b>Average Counter Difference (excluding -100 jumps):</b> {avg_diff_no_rollover:.4f}",
        f"<b>Average Time Interval Between Samples:</b> {avg_time_interval:.6f} seconds ({avg_time_interval * 1000:.2f} ms)",
    ]
    for line in summary_lines:
        story.append(Paragraph(line, styles["Normal"]))
        story.append(Spacer(1, 0.08 * inch))

    story.append(Spacer(1, 0.15 * inch))
    story.append(Image(counter_img, width=6.2 * inch, height=3.6 * inch))
    story.append(Spacer(1, 0.15 * inch))
    story.append(Image(diff_img, width=6.2 * inch, height=3.6 * inch))

    doc.build(story)
    print(f"Saved PDF report to {pdf_filename}")


def main():
    ser = serial.Serial("/dev/cu.usbmodem11201", 9600, timeout=1)
    try:
        x, y, times = collect_samples(ser, target_count=200)
    finally:
        ser.close()
    differences = [y[i + 1] - y[i] for i in range(len(y) - 1)]
    plot_counter(x, y, "counter.png")
    plot_differences(x, differences, "difference.png")
    unexpected_jumps, avg_diff_no_rollover, avg_time_interval = analyze_statistics(x, differences)

    make_report(
        pdf_filename="firmware_report.pdf",
        counter_img="counter.png",
        diff_img="difference.png",
        unexpected_jumps=unexpected_jumps,
        avg_diff_no_rollover=avg_diff_no_rollover,
        avg_time_interval=avg_time_interval,
    )

    plt.show()


if __name__ == "__main__":
    main()



