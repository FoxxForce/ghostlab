import java.io.*;
import java.net.*;

public class Client{
    public static boolean VERB = false;
    public static void main(String[] args){
        try{
            if(args.length<3){
                System.out.println("3 arguments attendus : Port UDP, Adresse serveur et Port serveur");
                return;
            }
            Socket sock = new Socket(args[1], Integer.valueOf(args[2]));
            BufferedReader br = new BufferedReader(new InputStreamReader(sock.getInputStream()));
            PrintWriter pw = new PrintWriter(new OutputStreamWriter(sock.getOutputStream()));
            Request rq = new Request(br, pw, sock.getOutputStream(), args[0]);
            rq.recvReplyGAME();
            while(rq.requestBeforeGame()){
            }
            Runnable run1 = ()->{
                try{
                    MulticastSocket mso=new MulticastSocket(rq.getPortMulticast());
                    mso.joinGroup(InetAddress.getByName(rq.getIpMulticast()));
                    byte[]data=new byte[250];
                    DatagramPacket paquet=new DatagramPacket(data,data.length);
                    while(true){
                        mso.receive(paquet);
                        String message = new String(paquet.getData(),0,paquet.getLength());
                        if(message.substring(0,6).equals("MESSA ")){
                            System.out.println("Message multicast - " + message.substring(6, 14) + " :"+ message.substring(14, message.length()-3));
                        }
                        else if(message.substring(0,6).equals("SCORE ")){
                            System.out.println("Fantome attrapé ! - " + message.substring(6, 14) + " : "+ "score =" + message.substring(14, 19) + " x ="+message.substring(19, 23) + " y ="+message.substring(23, 27) );
                        }
                        else{
                            System.out.println("Message multicast reçu non conforme : " + message);
                        }
                    }
                }catch(Exception e){
				    System.out.println(e);
                }
            };
             Runnable run2 = ()->{
                try{
                    DatagramSocket dso=new DatagramSocket(Integer.valueOf(args[0]));
                    byte[]data=new byte[250];
                    DatagramPacket paquet=new DatagramPacket(data,data.length);
                    while(true){
                        dso.receive(paquet);
                        String message = new String(paquet.getData(),0,paquet.getLength());
                        if(message.substring(0,6).equals("MESSP ")){
                            System.out.println("Message privé - " + message.substring(6, 14) + " :"+ message.substring(14, message.length()-3));
                        }else{
                            System.out.println("Message privé reçu non conforme : " + message);
                        }
                    }
                }catch(Exception e){
				    System.out.println(e);
                }
            };
            Thread t1 = new Thread(run1);
            Thread t2 = new Thread(run2);
			t1.start();
            t2.start();
            rq.recvReplyPOSIT();
            while(true){
                rq.requestDuringGame();
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }
}