#![no_std]
extern crate alloc;
use core::{alloc::{GlobalAlloc, Layout}, cell::UnsafeCell};
use pocketjs_core::{spec, Ui};
extern "C" {
    fn pocket_alloc(size: usize, align: usize) -> *mut u8;
    fn pocket_free(ptr: *mut u8);
    fn pocket_fault(code: u32) -> !;
}
struct HostAllocator;
unsafe impl GlobalAlloc for HostAllocator {
    unsafe fn alloc(&self, l: Layout) -> *mut u8 { pocket_alloc(l.size(), l.align()) }
    unsafe fn dealloc(&self, p: *mut u8, _: Layout) { pocket_free(p) }
}
#[global_allocator]
static ALLOCATOR: HostAllocator = HostAllocator;
#[panic_handler]
fn panic(_: &core::panic::PanicInfo) -> ! { unsafe { pocket_fault(1) } }
// Only the foreground C main loop may call these exports. Never call from ISR.
struct State { ui: Option<Ui>, nodes: [i32;8], page: u32 }
struct Foreground(UnsafeCell<State>);
unsafe impl Sync for Foreground {}
static STATE: Foreground = Foreground(UnsafeCell::new(State { ui:None, nodes:[0;8], page:2 }));
#[repr(C)]
pub struct PocketBox { x:i32, y:i32, w:i32, h:i32 }
const OVERVIEW: [[i32;4];8] = [
    [12,48,376,48], [12,104,88,88], [108,104,88,88], [300,104,88,88],
    [12,200,88,88], [108,200,88,88], [300,200,88,88], [204,104,88,184],
];
const SETTINGS: [[i32;4];8] = [
    [12,48,184,180], [204,48,184,180], [12,236,376,42],
    [0,0,0,0], [0,0,0,0], [0,0,0,0], [0,0,0,0], [0,0,0,0],
];
#[no_mangle]
pub extern "C" fn pocket_native_init() {
    unsafe {
        let state=&mut *STATE.0.get();
        if state.ui.is_some() { pocket_fault(4); }
        let mut ui=Ui::new(); ui.set_viewport(400.0,300.0);
        for node in &mut state.nodes {
            *node=ui.create_node(spec::NodeType::View as u8);
            ui.set_prop(*node,spec::prop::POS_TYPE,spec::PosType::Absolute as u8 as f64);
            ui.insert_before(spec::ROOT_ID,*node,0);
        }
        state.ui=Some(ui);
    }
}
// Native layout + custom monochrome paint. Caller owns eight writable boxes.
#[no_mangle]
pub unsafe extern "C" fn pocket_native_layout(page:u32, out:*mut PocketBox) {
    if page>1 || out.is_null() { pocket_fault(5); }
    let state=&mut *STATE.0.get();
    let ui=match state.ui.as_mut() {Some(ui)=>ui,None=>pocket_fault(5)};
    if state.page!=page {
        let geometry=if page==0 { &OVERVIEW } else { &SETTINGS };
        for (id,rect) in state.nodes.iter().zip(geometry) {
            for (prop,value) in [spec::prop::INSET_L,spec::prop::INSET_T,spec::prop::WIDTH,spec::prop::HEIGHT].iter().zip(rect) {
                ui.set_prop(*id,*prop,*value as f64);
            }
        }
        state.page=page;
    }
    ui.relayout_outputs();
    for (i,id) in state.nodes.iter().enumerate() {
        let (x,y,w,h)=match ui.layout_of(*id) {Some(rect)=>rect,None=>pocket_fault(5)};
        out.add(i).write(PocketBox {x:x as i32,y:y as i32,w:w as i32,h:h as i32});
    }
}
