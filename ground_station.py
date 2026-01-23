import socket
import time

# satellite configuration
SAT_IP = "127.0.0.1"
SAT_PORT = 8080


def send_command(cmd_id):
    """Sends a UDP packet containing the command ID to the satellite."""
    try:
        # Create a UDP socket
        # AF_INET = IPv4, SOCK_DGRAM = UDP
        with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as sock:
            message = str(cmd_id).encode('utf-8')
            sock.sendto(message, (SAT_IP, SAT_PORT))

            print(f"[SENT] Command {cmd_id} uplinked to Sentinel.")

    except Exception as e:
        print(f"[ERROR] Failed to send command: {e}")



def main():
    print("=======================================")
    print("      SENTINEL GROUND STATION v1.0     ")
    print("=======================================")
    print("Connected to: {}:{}".format(SAT_IP, SAT_PORT))
    
    while True:
        print("\nAvailable Uplink Commands:")
        print("1 - RESET_SENSORS")
        print("2 - TOGGLE_LOGGING")
        print("3 - SIMULATE_ERROR (Priority Inversion Trap)")
        print("q - QUIT")
        
        choice = input("\nEnter Command ID > ")
        
        if choice.lower() == 'q':
            print("Closing Ground Station link...")
            break
        
        if choice in ['1', '2', '3']:
            send_command(int(choice))
        else:
            print("[!] Invalid Command ID.")

if __name__ == "__main__":
    main()