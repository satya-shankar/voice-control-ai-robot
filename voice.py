"""Continuous voice controller for Smart Voice Control AI Robot.
Set ROBOT_PORT (for example COM3) before running. Internet is needed for Google speech recognition.
"""
import os
import sys
import time
import serial
import speech_recognition as sr

SERIAL_PORT = os.getenv("ROBOT_PORT", "COM3")
BAUD_RATE = 9600
COMMANDS = {
    "forward": "F", "move forward": "F", "move ahead": "F", "go ahead": "F",
    "backward": "B", "go back": "B", "reverse": "B",
    "left": "L", "turn left": "L", "right": "R", "turn right": "R",
    "stop": "S", "halt": "S", "line mode": "A", "follow line": "A", "line follow": "A",
}

def map_command(text):
    normalized = " ".join(text.lower().strip().split())
    if normalized in COMMANDS:
        return COMMANDS[normalized]
    words = set(normalized.split())
    if "stop" in words or "halt" in words: return "S"
    if "forward" in words or "ahead" in words: return "F"
    if "backward" in words or "reverse" in words: return "B"
    if "left" in words: return "L"
    if "right" in words: return "R"
    if "line" in words and ("follow" in words or "mode" in words): return "A"
    return None

def main():
    recognizer = sr.Recognizer()
    recognizer.pause_threshold = 0.6
    try:
        robot = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    except serial.SerialException as exc:
        print(f"Could not open {SERIAL_PORT}: {exc}")
        print("Check ROBOT_PORT, Bluetooth pairing and COM port.")
        return 1
    print(f"Connected on {SERIAL_PORT}. Say forward, backward, left, right, stop or line mode.")
    print("Press Ctrl+C to exit.")
    try:
        with sr.Microphone() as microphone:
            recognizer.adjust_for_ambient_noise(microphone, duration=0.8)
            while True:
                try:
                    audio = recognizer.listen(microphone, timeout=5, phrase_time_limit=3)
                    spoken = recognizer.recognize_google(audio)
                    command = map_command(spoken)
                    print(f"Heard: {spoken}")
                    if command:
                        robot.write(command.encode("ascii"))
                        print(f"Sent: {command}")
                    else:
                        print("Command not recognized; no movement command sent.")
                except sr.WaitTimeoutError:
                    continue
                except sr.UnknownValueError:
                    print("Could not understand. Try again.")
                except sr.RequestError as exc:
                    print(f"Speech service unavailable: {exc}")
                    time.sleep(1)
    except KeyboardInterrupt:
        print("\nSending stop and closing...")
    except (OSError, sr.MicrophoneError) as exc:
        print(f"Microphone error: {exc}")
        return 1
    finally:
        try:
            robot.write(b"S")
            time.sleep(0.1)
            robot.close()
        except serial.SerialException:
            pass
    return 0

if __name__ == "__main__":
    sys.exit(main())